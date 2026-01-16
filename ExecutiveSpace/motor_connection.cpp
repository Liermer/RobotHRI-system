#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>
#include <math.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <pthread.h> 
#include <sched.h>   
#include <iostream>
#include <iomanip>
#include <errno.h>
#include <limits.h>
#include "config.h"
#include "ethercat.h"
#include "motor_control.hpp"
#include "motor_connection.hpp"

// === 网口配置 ===
#define ETHERCAT_IFNAME "eno1"

// === 配置宏 ===
#ifndef CSV_PATH_OUT
#define CSV_PATH_OUT "output/motor_log"
#endif
#ifndef CSV_ZERO_CHECK_CNT
#define CSV_ZERO_CHECK_CNT 10
#endif
#ifndef CSV_ZERO_TOL_DEG
#define CSV_ZERO_TOL_DEG 1.0f
#endif
#ifndef CSV_ZERO_GOOD_MIN
#define CSV_ZERO_GOOD_MIN 8
#endif
#ifndef LOG_DT_MS
#define LOG_DT_MS 10
#endif

// === ANSI 颜色 ===
#define ANSI_RESET   "\033[0m"
#define ANSI_RED     "\033[31m"
#define ANSI_GREEN   "\033[32m"
#define ANSI_YELLOW  "\033[33m"
#define ANSI_BLUE    "\033[34m"
#define ANSI_MAGENTA "\033[35m"
#define ANSI_CYAN    "\033[36m"
#define ANSI_BOLD    "\033[1m"
#define ANSI_CLEAR_LINE "\033[2K\r" 

// === 全局变量 ===
bool is_first_connection = true;
FILE* log_file = nullptr;  
struct termios g_original_term; 
float elapsed_ms = 0.0f;  
int send_command = 0;  

// 双线程共享变量
volatile bool g_is_moving = false;
volatile float g_last_hip_left = 0.0f; 
volatile float g_last_knee_left = 0.0f; 
volatile float g_last_ankle_left = 0.0f; 
volatile float g_last_hip_right = 0.0f; 
volatile float g_last_knee_right = 0.0f; 
volatile float g_last_ankle_right = 0.0f; 

// 内部目标变量
float g_target_hip_left = 0.0f;
float g_target_knee_left = 0.0f;
float g_target_ankle_left = 0.0f;
float g_target_hip_right = 0.0f;
float g_target_knee_right = 0.0f;
float g_target_ankle_right = 0.0f;

// 线程控制
pthread_t ecat_thread;
volatile bool g_run_thread = true;
pthread_mutex_t data_mutex = PTHREAD_MUTEX_INITIALIZER;

// 外部引用
extern EtherCAT_Msg Tx_Message[4]; 

// 声明
int readKey();
void setRawMode();
void restoreTerminal();
void key_system();
void safe_exit(int code);
static int check_motor_stall_temperature();

// 信号处理
void signal_handler(int signum) {
    printf("\n" ANSI_RED ">>> Caught signal %d, Saving & Exiting...\n" ANSI_RESET, signum);
    safe_exit(signum);
}

// 安全退出
void safe_exit(int code) {
    g_run_thread = false;
    restoreTerminal();

    if (log_file) {
        fflush(log_file);
        fclose(log_file);
        log_file = nullptr;
        printf(ANSI_GREEN ">>> Data Log Saved Successfully.\n" ANSI_RESET);
    }
    exit(code);
}

// ****************** EtherCAT Thread ******************
void *ethercat_loop(void *ptr) {
    (void)ptr;
    struct timespec next_period, now;
    clock_gettime(CLOCK_MONOTONIC, &next_period);
    long period_ns = 1000000; // 1ms

    while (g_run_thread) {
        pthread_mutex_lock(&data_mutex);
        EtherCAT_Command_Set(g_target_hip_left, g_target_knee_left, g_target_ankle_left, 
                             g_target_hip_right, g_target_knee_right, g_target_ankle_right);
        pthread_mutex_unlock(&data_mutex);

        ec_send_processdata();
        int wkc = ec_receive_processdata(EC_TIMEOUTRET);
        if (wkc > 0) EtherCAT_Data_Get(); 

        next_period.tv_nsec += period_ns;
        while (next_period.tv_nsec >= 1000000000) {
            next_period.tv_nsec -= 1000000000;
            next_period.tv_sec++;
        }
        clock_gettime(CLOCK_MONOTONIC, &now);
        if (now.tv_sec > next_period.tv_sec || 
           (now.tv_sec == next_period.tv_sec && now.tv_nsec > next_period.tv_nsec)) {
            next_period = now; 
        } else {
            clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &next_period, NULL);
        }
    }
    return NULL;
}

// ****************** FSM 接口 ******************
void motor_state_send(float h_l, float k_l, float a_l, float h_r, float k_r, float a_r) {
    pthread_mutex_lock(&data_mutex);
    g_target_hip_left = h_l; g_target_knee_left = k_l; g_target_ankle_left = a_l;
    g_target_hip_right = h_r; g_target_knee_right = k_r; g_target_ankle_right = a_r;
    
    // 同步给主循环
    g_last_hip_left = h_l; g_last_knee_left = k_l; g_last_ankle_left = a_l;
    g_last_hip_right = h_r; g_last_knee_right = k_r; g_last_ankle_right = a_r;
    pthread_mutex_unlock(&data_mutex);

    // 记录数据
    if (log_file) {
        // Cmd: 发送的目标值; Act: 读取的实际值
        fprintf(log_file, "%.3f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%d\n", 
            elapsed_ms, 
            h_l, k_l, a_l, h_r, k_r, a_r, // Cmd
            rv_motor_msg[0].angle_actual_rad, rv_motor_msg[1].angle_actual_rad, rv_motor_msg[2].angle_actual_rad, // Act L
            rv_motor_msg[3].angle_actual_rad, rv_motor_msg[4].angle_actual_rad, rv_motor_msg[5].angle_actual_rad, // Act R
            send_command);
    }

    usleep(2000); 
    elapsed_ms += 2.0f;
}

void motor_state_get() { usleep(1000); }

static int check_motor_stall_temperature(void) {
    for (int i = 0; i < ec_slavecount; i++) { 
        uint8_t temp = rv_motor_msg[i].temperature;
        if (temp >= 90) {
            printf(ANSI_RED "\n⚠️ [CRIT] Temp: %d°C\n" ANSI_RESET, temp);
            safe_exit(1); 
            return 1;
        }
    }
    return 0;
}

// 【关键修正】完全恢复你提供的完整参数
void para_init(void)
{
    //----------------- Left Leg -----------------
    motor_limit[LEFT][HIP].id = LH;
    motor_limit[LEFT][HIP].angle_limit_max   =  13.0f;   
    motor_limit[LEFT][HIP].angle_limit_min   = -125.0f;   
    motor_limit[LEFT][HIP].speed_limit   =  3000.0f;   
    motor_limit[LEFT][HIP].current_limit =  4000.0f;   

    motor_limit[LEFT][KNEE].id = LK;
    motor_limit[LEFT][KNEE].angle_limit_max   =  128.0f;   
    motor_limit[LEFT][KNEE].angle_limit_min   = -0.0f;    
    motor_limit[LEFT][KNEE].speed_limit   =  1200.0f;   
    motor_limit[LEFT][KNEE].current_limit =  4000.0f;

    motor_limit[LEFT][ANKLE].id = LA;
    motor_limit[LEFT][ANKLE].angle_limit_max   =  35.0f;  
    motor_limit[LEFT][ANKLE].angle_limit_min   = -15.0f;   
    motor_limit[LEFT][ANKLE].speed_limit   =  1200.0f;   
    motor_limit[LEFT][ANKLE].current_limit =  400.0f;   
    //----------------- Right Leg -----------------
    motor_limit[RIGHT][HIP].id = RH;
    motor_limit[RIGHT][HIP].angle_limit_max   =  125.0f;
    motor_limit[RIGHT][HIP].angle_limit_min   = -13.0f;
    motor_limit[RIGHT][HIP].speed_limit   =  3000.0f;   
    motor_limit[RIGHT][HIP].current_limit =  4000.0f;   

    motor_limit[RIGHT][KNEE].id = RK;
    motor_limit[RIGHT][KNEE].angle_limit_max   =  0.0f;   
    motor_limit[RIGHT][KNEE].angle_limit_min   = -128.0f;    
    motor_limit[RIGHT][KNEE].speed_limit   =  1200.0f;   
    motor_limit[RIGHT][KNEE].current_limit =  4000.0f;

    motor_limit[RIGHT][ANKLE].id = RA;
    motor_limit[RIGHT][ANKLE].angle_limit_max   =  15.0f;  
    motor_limit[RIGHT][ANKLE].angle_limit_min   = -35.0f;   
    motor_limit[RIGHT][ANKLE].speed_limit   =  1200.0f;   
    motor_limit[RIGHT][ANKLE].current_limit =  400.0f;   
}

void print_controls_menu() {
    printf("\n" ANSI_BOLD ANSI_CYAN);
    printf("========================================================\n");
    printf("            ROBOT HRI CONTROL INTERFACE                 \n");
    printf("========================================================\n" ANSI_RESET);
    printf("  " ANSI_YELLOW "UP" ANSI_RESET ": Step  |  " ANSI_RED "Q" ANSI_RESET ": Quit\n");
    printf("  [1]Normal [2]Double [3]UpStair [4]DownStair\n");
    printf("  [5]UpSlope [6]DownSlope [7]Stones\n");
    printf("========================================================\n");
}

void print_mode_switch(const char* mode_name, int mode_id) {
    (void)mode_id;
    printf(ANSI_CLEAR_LINE ANSI_GREEN ">>> [MODE] %s\n" ANSI_RESET, mode_name);
}

void MotorSlow(float *rec , float target , float slow_Inc)
{
  if(fabs(*rec) - fabs(target) < 0);
  if(fabs(*rec) - fabs(target) > 0);
    
  if(fabs(*rec - target) < slow_Inc) *rec = target;
  else {
    if((*rec) > target) (*rec) -= slow_Inc;
    if((*rec) < target) (*rec) += slow_Inc;
  }
}


static int file_exists(const char *p) {
    return access(p, F_OK) == 0;
}

static void ensure_dir(const char *dir) {
    if (mkdir(dir, 0755) != 0 && errno != EEXIST) {
        perror("mkdir");
    }
}

// 从 exe 所在目录向上最多找 6 层，找 CMakeLists.txt 作为工程根目录
static int find_project_root(char *out, size_t n) {
    char exe[PATH_MAX];
    ssize_t len = readlink("/proc/self/exe", exe, sizeof(exe) - 1);
    if (len <= 0) return -1;
    exe[len] = '\0';

    // 取 exe 的目录
    char dir[PATH_MAX];
    strncpy(dir, exe, sizeof(dir));
    dir[sizeof(dir) - 1] = '\0';
    char *slash = strrchr(dir, '/');
    if (!slash) return -1;
    *slash = '\0';

    for (int i = 0; i < 6; i++) {
        char cmk[PATH_MAX];
        snprintf(cmk, sizeof(cmk), "%s/CMakeLists.txt", dir);
        if (file_exists(cmk)) {
            strncpy(out, dir, n);
            out[n - 1] = '\0';
            return 0;
        }
        // 向上一级
        char *s = strrchr(dir, '/');
        if (!s) break;
        if (s == dir) { // 到根了
            dir[1] = '\0';
        } else {
            *s = '\0';
        }
    }
    return -1;
}

static void build_log_filename(char *dst, size_t n) {
    time_t now = time(NULL);
    struct tm tm_now;
    localtime_r(&now, &tm_now);

    char ts[32];
    strftime(ts, sizeof(ts), "%Y%m%d_%H%M%S", &tm_now);

    char root[PATH_MAX];
    if (find_project_root(root, sizeof(root)) == 0) {
        char outdir[PATH_MAX];
        snprintf(outdir, sizeof(outdir), "%s/output", root);
        ensure_dir(outdir);
        snprintf(dst, n, "%s/output/motor_log_%s.csv", root, ts);
    } else {
        // 找不到工程根目录就退化到当前目录下 output/
        ensure_dir("output");
        snprintf(dst, n, "output/motor_log_%s.csv", ts);
    }
}

// ****************** 初始化 ******************
bool zero_set_completed = false;
bool zero_set_started = false;

void motor_control_init()
{
    signal(SIGINT, signal_handler);
    para_init();
    print_controls_menu(); 

    printf("SOEM Init...\n");
    EtherCAT_Init((char*)ETHERCAT_IFNAME);
    if (ec_slavecount <= 0) {
        fprintf(stderr, ANSI_RED "❌ No Slaves!\n" ANSI_RESET); return;
    }
    
    char log_path[256];
    build_log_filename(log_path, sizeof log_path);
    log_file = fopen(log_path, "w");
    if (log_file) { fprintf(log_file,
        "elapsed_ms,cmd_lh,cmd_lk,cmd_la,cmd_rh,cmd_rk,cmd_ra,"
        "act_lh,act_lk,act_la,act_rh,act_rk,act_ra,send_command\n"); fflush(log_file); }

    
    // ============================================
    // 【核心修复】安全预热，绝对不发 0 位置指令
    // ============================================
    printf("Wait Data (2s)...\n");
    for (int retry = 0; retry < 50; retry++) {
        EtherCAT_Motor_get();
        ec_send_processdata();
        ec_receive_processdata(EC_TIMEOUTRET);
        EtherCAT_Data_Get();
    }
    // for(int i=0; i<200; i++) { 
    //     for (int retry = 0; retry < 50; retry++) {
    //         EtherCAT_Motor_get();
    //         ec_send_processdata();
    //         ec_receive_processdata(EC_TIMEOUTRET);
    //         EtherCAT_Data_Get();
    //     }
    //     int wkc = ec_receive_processdata(EC_TIMEOUTRET);
    //     if (wkc >= ec_group[0].outputsWKC) {    
    //         // 只要读到数据，立刻跳出，此时还没给电机发过任何运动指令
    //         // === 【修改】遍历检测所有 6 个关节 ===
    //         bool data_valid = false;
            
    //         // 检查前 6 个电机
    //         // 注意：这里假设 ec_slavecount >= 1，且数据都在 rv_motor_msg 0~5 中
    //         for (int m = 0; m < 6; m++) {
    //             // 只要任意一个关节读数 > 0.001 (约0.05度)，就认为数据有效
    //             if (fabs(rv_motor_msg[m].angle_actual_rad) > 0.001f) {
    //                 data_valid = true;
    //                 // 打印出来是哪个关节有数了，方便调试
    //                 printf("Detected valid data on Motor ID %d: %.4f\n", 
    //                        rv_motor_msg[m].motor_id, rv_motor_msg[m].angle_actual_rad);
    //                 break;
    //             }
    //         }

    //         if (data_valid) {
    //             break; // 跳出等待循环
    //         }
    //     }
    //     usleep(10000); 
    // }

    // 4. 启动线程
    // 线程启动后的第一次循环，会发送 g_target (30度)
    // 所以电机感觉到的指令是：保持在 30 度 -> 此时它是静止的
    g_run_thread = true;
    pthread_create(&ecat_thread, NULL, ethercat_loop, NULL);
    printf(ANSI_GREEN ">>> Thread Started.\n" ANSI_RESET);
    
    setRawMode(); 
}

// ****************** 主循环 ******************
void motor_control()
{
    static int print_timer = 0;
    static int heartbeat_icon = 0;
    const char* icons = "|/-\\"; 

    if(is_first_connection){
        motor_control_init();
        is_first_connection = false;
        setvbuf(stdout, NULL, _IONBF, 0); // 禁用缓冲
    }

    // 主循环死循环，处理 UI 和按键
    while (g_run_thread) {
        key_system();

        // === 归零逻辑 ===
        if (!zero_set_completed && !zero_set_started) {
            pthread_mutex_lock(&data_mutex);
            g_target_hip_left   = rv_motor_msg[0].angle_actual_float / 57.3f;
            g_target_knee_left  = rv_motor_msg[1].angle_actual_float / 57.3f;
            g_target_ankle_left = rv_motor_msg[2].angle_actual_float / 57.3f;
            g_target_hip_right  = -rv_motor_msg[3].angle_actual_float / 57.3f;
            g_target_knee_right = -rv_motor_msg[4].angle_actual_float / 57.3f;
            g_target_ankle_right= -rv_motor_msg[5].angle_actual_float / 57.3f;

            // 3. 将 g_last 也设为 30度
            g_last_hip_left = g_target_hip_left;
            g_last_knee_left = g_target_knee_left;
            g_last_ankle_left = g_target_ankle_left;
            g_last_hip_right = g_target_hip_right;
            g_last_knee_right = g_target_knee_right;
            g_last_ankle_right = g_target_ankle_right;
            zero_set_started = true;

            pthread_mutex_unlock(&data_mutex);

            float hl, kl, al, hr, kr, ar;
            pthread_mutex_lock(&data_mutex);
            hl = g_target_hip_left;  kl = g_target_knee_left;  al = g_target_ankle_left;
            hr = g_target_hip_right; kr = g_target_knee_right; ar = g_target_ankle_right;
            pthread_mutex_unlock(&data_mutex);

            printf(ANSI_YELLOW "Init Rad: AnkR:%.3f AnkL:%.3f\n" ANSI_RESET, al, ar);
        }
        
        if (zero_set_started && !zero_set_completed) {
            float ramp = 0.0005f;
            pthread_mutex_lock(&data_mutex);
            MotorSlow(&g_target_ankle_left, 0.0f, ramp);
            MotorSlow(&g_target_knee_left, 0.0f, ramp);
            MotorSlow(&g_target_hip_left, 0.0f, ramp);
            MotorSlow(&g_target_ankle_right, 0.0f, ramp);
            MotorSlow(&g_target_knee_right, 0.0f, ramp);
            MotorSlow(&g_target_hip_right, 0.0f, ramp);
            
            g_last_hip_left = g_target_hip_left;
            g_last_knee_left = g_target_knee_left;
            g_last_ankle_left = g_target_ankle_left;
            g_last_hip_right = g_target_hip_right;
            g_last_knee_right = g_target_knee_right;
            g_last_ankle_right = g_target_ankle_right;

            float total_err_left = fabsf(g_target_hip_left) + fabsf(g_target_knee_left) + fabsf(g_target_ankle_left);
            float total_err_right = fabsf(g_target_ankle_right) + fabsf(g_target_knee_right) + fabsf(g_target_hip_right);
            pthread_mutex_unlock(&data_mutex);
            
            if (total_err_left < 0.05f && total_err_right < 0.05f) {
                zero_set_completed = true;
                printf(ANSI_CLEAR_LINE ANSI_GREEN ">>> Zero Done!\r\n" ANSI_RESET);
            }
        }

        // === 状态显示 ===
        print_timer++;
        if (print_timer > 20) { 
            print_timer = 0;
            heartbeat_icon = (heartbeat_icon + 1) % 4;
            printf(ANSI_CLEAR_LINE ANSI_CYAN "[RUN]%c M:%d|Mov:%d| L:%.2f %.2f %.2f | R:%.2f %.2f %.2f\r" ANSI_RESET, 
                icons[heartbeat_icon],
                (int)g_user_mode, 
                g_is_moving, 
                g_target_hip_left,    // 髋
                g_target_knee_left,   // 膝
                g_target_ankle_left,
                g_target_hip_right,    // 髋
                g_target_knee_right,   // 膝
                g_target_ankle_right); // 踝
            fflush(stdout); 
        }

        if (check_motor_stall_temperature()) {
            safe_exit(1);
        }

        usleep(5000); // 5ms 循环周期
    }
}

// ****************** 按键处理 ******************
void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &g_original_term);
}

void setRawMode() {
    tcgetattr(STDIN_FILENO, &g_original_term);
    struct termios raw = g_original_term;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

int readKey() {
    fd_set set;
    FD_ZERO(&set);
    FD_SET(STDIN_FILENO, &set);
    struct timeval timeout = {0, 0}; 
    
    if (select(STDIN_FILENO + 1, &set, NULL, NULL, &timeout) > 0) {
        char buf = 0;
        if (read(STDIN_FILENO, &buf, 1) > 0) {
            if (buf == 27) { 
                char seq[2];
                if (read(STDIN_FILENO, &seq[0], 1) > 0 && read(STDIN_FILENO, &seq[1], 1) > 0) {
                    if (seq[0] == '[') {
                        switch(seq[1]) {
                            case 'A': return 1; 
                            case 'B': return 2; 
                            case 'C': return 3; 
                            case 'D': return 4; 
                        }
                    }
                }
            }
            return buf;
        }
    }
    return 0;
}

void key_system() {
    int k = readKey();
    if (k == 0) return; 

    printf(ANSI_CLEAR_LINE);

    if (k == 1) { // Up
        if (!g_is_moving) {
            g_walk_cmd = true; 
            printf(ANSI_YELLOW ">>> Trigger Step\r\n" ANSI_RESET);
        }
        return;
    }
    
    if (k == '1') { g_user_mode = static_cast<int>(UserMode::NORMAL_WALK); printf(">>> Mode: Normal\r\n"); return; }
    if (k == '2') { g_user_mode = static_cast<int>(UserMode::DOUBLE_STANCE); printf(">>> Mode: Double\r\n"); return; }
    if (k == '3') { g_user_mode = static_cast<int>(UserMode::UPSTAIRS); printf(">>> Mode: Upstairs\r\n"); return; }
    if (k == '4') { g_user_mode = static_cast<int>(UserMode::DOWNSTAIRS); printf(">>> Mode: Downstairs\r\n"); return; }
    if (k == '5') { g_user_mode = static_cast<int>(UserMode::UPSLOPES); printf(">>> Mode: UpSlopes\r\n"); return; }
    if (k == '6') { g_user_mode = static_cast<int>(UserMode::DOWNSLOPES); printf(">>> Mode: DownSlopes\r\n"); return; }
    if (k == '7') { g_user_mode = static_cast<int>(UserMode::STEPPING_STONES); printf(">>> Mode: Stones\r\n"); return; }

    if (k == 'q' || k == 'Q') {
        safe_exit(0);
    }
}