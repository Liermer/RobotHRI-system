#include "FSM_config.hpp"
#include "FSM.hpp"
#include "walk_fsms.hpp"
#include "double_stance_fsms.hpp"
#include "motor_connection.hpp" // 【关键】包含头文件以访问 g_is_moving 和 g_last_...
#include <iostream>
#include <cmath> // fabs, fabsf
#include <Eigen/Dense>

FSMState g_double_stance_state = {0};
FSM g_double_stance_fsms = {0};

static void showDoubleStanceFSMs()
{
    showFSM(&g_double_stance_fsms);
}

void initialDoubleStanceState(void)
{
    initializeFSM(&g_double_stance_fsms, "DoubleStanceFSMs");
    g_double_stance_state.showFSMs = showDoubleStanceFSMs;
    g_double_stance_state.state_status = STATE_INITIALIZED;
}

// 刚进入状态时执行一次
void intoDoubleStanceState(void)
{
    std::cout << ">>> [FSM] 进入双支撑/归零模式 (等待指令...)" << std::endl;
}

void exitDoubleStanceState(void)
{
}

// 持续循环执行
void runDoubleStanceState(void)
{
    // 1. 读取全局按键指令
    if (g_walk_cmd.load()) {
        
        g_walk_cmd = false; // 消费指令

        std::cout << ">>> [Double Stance] 触发归零动作..." << std::endl;

        // === 抢占控制权 ===
        g_is_moving = true;

        for (int retry = 0; retry < 50; ++retry) {
            EtherCAT_Motor_get();
            ec_send_processdata();
            ec_receive_processdata(EC_TIMEOUTRET);
            EtherCAT_Data_Get();
        }

        // 3. 获取当前实际角度作为起点 (使用 angle_actual_float)
        float current_target_hip_left   = rv_motor_msg[0].angle_actual_float / 57.3f;
        float current_target_knee_left  = rv_motor_msg[1].angle_actual_float / 57.3f;
        float current_target_ankle_left = rv_motor_msg[2].angle_actual_float / 57.3f;
        
        float current_target_hip_right   = rv_motor_msg[3].angle_actual_float / 57.3f;
        float current_target_knee_right  = rv_motor_msg[4].angle_actual_float / 57.3f;
        float current_target_ankle_right = rv_motor_msg[5].angle_actual_float / 57.3f;

        // 4. 定义斜坡参数
        float ramp_step = 0.0005f;  
        float tolerance = 0.01f;    
        bool reached = false;

        // 5. 阻塞式循环：直到所有电机归零
        while (!reached) {
            
            // 计算下一步的设定值 (向 0.0 逼近)
            MotorSlow(&current_target_hip_left,   0.0f, ramp_step);
            MotorSlow(&current_target_knee_left,  0.0f, ramp_step);
            MotorSlow(&current_target_ankle_left, 0.0f, ramp_step);
            MotorSlow(&current_target_hip_right,  0.0f, ramp_step);
            MotorSlow(&current_target_knee_right, 0.0f, ramp_step);
            MotorSlow(&current_target_ankle_right,0.0f, ramp_step);

            // 发送指令给电机
            motor_state_send(current_target_hip_left, 
                             current_target_knee_left, 
                             current_target_ankle_left, 
                             current_target_hip_right, 
                             current_target_knee_right, 
                             current_target_ankle_right); 

            // === 【关键】同步更新全局最后位置 ===
            g_last_hip_left = current_target_hip_left;
            g_last_knee_left = current_target_knee_left;
            g_last_ankle_left = current_target_ankle_left;
            g_last_hip_right = current_target_hip_right;
            g_last_knee_right = current_target_knee_right;
            g_last_ankle_right = current_target_ankle_right;

            // 检查是否所有电机都已接近 0 (全关节检查)
            if (fabsf(current_target_hip_left) < tolerance &&
                fabsf(current_target_knee_left) < tolerance &&
                fabsf(current_target_ankle_left) < tolerance &&
                fabsf(current_target_hip_right) < tolerance &&
                fabsf(current_target_knee_right) < tolerance &&
                fabsf(current_target_ankle_right) < tolerance) {
                reached = true;
            }
        }

        std::cout << ">>> [Double Stance] 归零完成." << std::endl;

        // === 释放控制权 ===
        g_is_moving = false;
    }
}

unsigned int checkConditonOfDoubleStanceState(void)
{
    UserMode mode = static_cast<UserMode>(g_user_mode.load());
    switch (mode) {
        case UserMode::NORMAL_WALK:
            return WALK_FSM_ID_NORMAL_WALK;

        case UserMode::DOUBLE_STANCE:
            return WALK_FSM_ID_NONE; // 保持当前状态
            
        case UserMode::UPSTAIRS:
            return WALK_FSM_ID_UPSTAIRS_WALK;
            
        case UserMode::DOWNSTAIRS:
            return WALK_FSM_ID_DOWNSTAIRS_WALK;
            
        case UserMode::UPSLOPES:
            return WALK_FSM_ID_UPSLOPES_WALK;
            
        case UserMode::DOWNSLOPES:
            return WALK_FSM_ID_DOWNSLOPES_WALK;
            
        case UserMode::STEPPING_STONES:
            return WALK_FSM_ID_STEPPINGSTONES_WALK;
            
        default:
            return WALK_FSM_ID_NONE;
    }
	return WALK_FSM_ID_NONE;
}