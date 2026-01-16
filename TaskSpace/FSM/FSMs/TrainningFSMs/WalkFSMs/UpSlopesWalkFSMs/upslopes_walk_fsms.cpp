#include "FSM_config.hpp"
#include "FSM.hpp"
#include "upslopes_walk_fsms.hpp"
// #include "mujoco_shared.hpp"
#include "motor_connection.hpp" // 【关键】确保包含此头文件以访问 g_is_moving 和 g_last_...
#include <iostream>
#include "../../CSV2Eigen/CSV2Eigen.hpp"
#include <Eigen/Dense>
#include <filesystem>
#include <string>

FSMState g_upslopes_walk_state = {0};
FSM g_upslopes_walk_fsms = {0};

static std::string this_dir() {
    namespace fs = std::filesystem;
    return fs::path(__FILE__).parent_path().string();
}

CSV2Eigen::DataProcessor upslopes_walk_dataProcessor(
    (std::filesystem::path(this_dir()) / "upslopes_walk_joint_data").string() + "/"
);
bool is_upslopes_walk_first_step = true; 
bool upslopes_walk_left_leg_swing = 0;

static void showUpSlopesWalkFSMs()
{
    showFSM(&g_upslopes_walk_fsms);
}

void initialUpSlopesWalkState(void)
{
    initializeFSM(&g_upslopes_walk_fsms, "UpSlopesWalkFSMs");
    g_upslopes_walk_state.showFSMs = showUpSlopesWalkFSMs;

    // ... (加载数据，保持不变) ...
    upslopes_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv");
    upslopes_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv");
    upslopes_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv");
    upslopes_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv");
    upslopes_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv");
    upslopes_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv");
    
    upslopes_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv");
    upslopes_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv");
    upslopes_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv");
    upslopes_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv");
    upslopes_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv");
    upslopes_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv");

    upslopes_walk_dataProcessor.last_step_hip_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "last_step_hip_support_joint_angle.csv");
    upslopes_walk_dataProcessor.last_step_knee_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "last_step_knee_support_joint_angle.csv");
    upslopes_walk_dataProcessor.last_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "last_step_ankle_support_joint_angle.csv");
    upslopes_walk_dataProcessor.last_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "last_step_hip_swing_joint_angle.csv");
    upslopes_walk_dataProcessor.last_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "last_step_knee_swing_joint_angle.csv");
    upslopes_walk_dataProcessor.last_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "last_step_ankle_swing_joint_angle.csv");
}

void intoUpSlopesWalkState(void)
{
    std::cout << ">>> [FSM] 进入上斜坡模式 (等待指令...)" << std::endl;
}

void exitUpSlopesWalkState(void)
{
}

// 【关键修改】 所有的执行逻辑都移动到 runState 中！
void runUpSlopesWalkState(void)
{
    bool walkCommand = g_walk_cmd.load();

    if (walkCommand) {
        g_walk_cmd = false;

        // === 【关键修改】抢占控制权 ===
        g_is_moving = true; 

        if (is_upslopes_walk_first_step) {
            is_upslopes_walk_first_step = 0;
            std::cout << ">>> 执行第一步 (First Step)..." << std::endl;
            int row = upslopes_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_sup = upslopes_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0);
                float t_knee_sup = upslopes_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0);
                float t_ankle_sup = -upslopes_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0);
                float t_hip_sw = upslopes_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0);
                float t_knee_sw = upslopes_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0);
                float t_ankle_sw = -upslopes_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_sup, t_knee_sup, t_ankle_sup, t_hip_sw, t_knee_sw, t_ankle_sw);
                
                // 更新全局位置
                g_last_hip_left = t_hip_sup; g_last_knee_left = t_knee_sup; g_last_ankle_left = t_ankle_sup;
                g_last_hip_right = t_hip_sw; g_last_knee_right = t_knee_sw; g_last_ankle_right = t_ankle_sw;
            }
            std::cout << ">>> 第一步完成" << std::endl;
        }
        else if (!upslopes_walk_left_leg_swing) {
            upslopes_walk_left_leg_swing = 1;
            std::cout << ">>> 迈左脚 (Left Step)..." << std::endl;
            int row = upslopes_walk_dataProcessor.hip_support_joint_angles.rows();
            
            for (int i = 0; i < row; i++) {
                float t_hip_l = upslopes_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_l = upslopes_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_l = -upslopes_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                float t_hip_r = upslopes_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_r = upslopes_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_r = -upslopes_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 更新全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈左脚完成" << std::endl;
        }
        else if (upslopes_walk_left_leg_swing) { 
            upslopes_walk_left_leg_swing = 0;
            std::cout << ">>> 迈右脚 (Right Step)..." << std::endl;
            int row = upslopes_walk_dataProcessor.hip_support_joint_angles.rows();
            
            for (int i = 0; i < row; i++) {
                float t_hip_l = upslopes_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_l = upslopes_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_l = -upslopes_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                float t_hip_r = upslopes_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_r = upslopes_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_r = -upslopes_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 更新全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈右脚完成" << std::endl;
        }

        // === 【关键修改】释放控制权 ===
        g_is_moving = false; 
    }
}

unsigned int checkConditonOfUpSlopesWalkState(void)
{
    UserMode mode = static_cast<UserMode>(g_user_mode.load());

    // 1. 如果模式没变，保持当前状态
    if (mode == UserMode::UPSLOPES) {
        return WALK_FSM_ID_NONE;
    }

    // === 如果代码走到这里，说明检测到模式切换请求 ===
    std::cout << ">>> [Switch] 检测到模式切换请求: " << (int)mode << "，执行上斜坡收腿..." << std::endl;

    // 获取收腿轨迹行数
    int row = upslopes_walk_dataProcessor.last_step_hip_support_joint_angles.rows();
            
    // 2. 抢占控制权
    g_is_moving = true;

    // 3. 执行“收腿”动作 (Last Step)
    if (upslopes_walk_left_leg_swing == 1) {
        // 情况A: 刚刚迈完左脚，现在收右脚
        for (int i = 0; i < row; i++) {
            float t_hip_l = upslopes_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_l = upslopes_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_l = -upslopes_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            float t_hip_r = upslopes_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_r = upslopes_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_r = -upslopes_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

            // 实时更新全局位置 (关键：防止跳变)
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
        std::cout << ">>> 收腿完成：左撑右收。" << std::endl;
    } 
    else {
        // 情况B: 刚刚迈完右脚，现在收左脚
        for (int i = 0; i < row; i++) {
            float t_hip_l = upslopes_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_l = upslopes_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_l = -upslopes_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            float t_hip_r = upslopes_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_r = upslopes_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_r = -upslopes_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

            // 实时更新全局位置
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
        std::cout << ">>> 收腿完成：右撑左收。" << std::endl;
    }

    // 4. 状态重置
    is_upslopes_walk_first_step = true; 
    upslopes_walk_left_leg_swing = 0; 

    // 5. 释放控制权
    g_is_moving = false;

    // 6. 根据目标模式跳转
    switch (mode) {
        case UserMode::NORMAL_WALK:     return WALK_FSM_ID_NORMAL_WALK;
        case UserMode::DOUBLE_STANCE:   return WALK_FSM_ID_DOUBLE_STANCE;
        case UserMode::UPSTAIRS:        return WALK_FSM_ID_UPSTAIRS_WALK;
        case UserMode::DOWNSTAIRS:      return WALK_FSM_ID_DOWNSTAIRS_WALK;
        case UserMode::UPSLOPES:        return WALK_FSM_ID_UPSLOPES_WALK;
        case UserMode::DOWNSLOPES:      return WALK_FSM_ID_DOWNSLOPES_WALK;
        case UserMode::STEPPING_STONES: return WALK_FSM_ID_STEPPINGSTONES_WALK;
        default:
            std::cerr << "Unknown target mode: " << (int)mode << std::endl;
            return WALK_FSM_ID_NONE;
    }
}