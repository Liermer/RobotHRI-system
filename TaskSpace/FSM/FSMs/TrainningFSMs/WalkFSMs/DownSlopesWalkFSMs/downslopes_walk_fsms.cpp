#include "FSM_config.hpp"
#include "FSM.hpp"
#include "walk_fsms.hpp"
#include "downslopes_walk_fsms.hpp"
#include "../../CSV2Eigen/CSV2Eigen.hpp"
#include "motor_connection.hpp" 
#include <iostream>
#include <Eigen/Dense>
#include <filesystem>
#include <string>

FSMState g_downslopes_walk_state = {0};
FSM g_downslopes_walk_fsms = {0};


static std::string this_dir() {
    namespace fs = std::filesystem;
    return fs::path(__FILE__).parent_path().string();
}

CSV2Eigen::DataProcessor downslopes_walk_dataProcessor(
    (std::filesystem::path(this_dir()) / "downslopes_walk_joint_data").string() + "/"
);

bool is_downslopes_walk_first_step = true; 
bool downslopes_walk_left_leg_swing = 0;

static void showDownSlopesWalkFSMs()
{
    showFSM(&g_downslopes_walk_fsms);
}

void initialDownSlopesWalkState(void)
{
    initializeFSM(&g_downslopes_walk_fsms, "DownSlopesWalkFSMs");
    g_downslopes_walk_state.showFSMs = showDownSlopesWalkFSMs;

    // ... (加载数据，保持不变) ...
    downslopes_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv");
    downslopes_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv");
    downslopes_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv");
    downslopes_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv");
    downslopes_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv");
    downslopes_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv");
    
    downslopes_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv");
    downslopes_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv");
    downslopes_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv");
    downslopes_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv");
    downslopes_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv");
    downslopes_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv");

    downslopes_walk_dataProcessor.last_step_hip_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "last_step_hip_support_joint_angle.csv");
    downslopes_walk_dataProcessor.last_step_knee_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "last_step_knee_support_joint_angle.csv");
    downslopes_walk_dataProcessor.last_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "last_step_ankle_support_joint_angle.csv");
    downslopes_walk_dataProcessor.last_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "last_step_hip_swing_joint_angle.csv");
    downslopes_walk_dataProcessor.last_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "last_step_knee_swing_joint_angle.csv");
    downslopes_walk_dataProcessor.last_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(downslopes_walk_dataProcessor.getCsvPath() + "last_step_ankle_swing_joint_angle.csv");
}

// 【修改 1】 into 只做状态提示
void intoDownSlopesWalkState(void)
{
    std::cout << ">>> [FSM] 进入下斜坡模式 (等待指令...)" << std::endl;
}

void exitDownSlopesWalkState(void)
{
}

// 【修改 2】 逻辑移入 runState
void runDownSlopesWalkState(void)
{
    bool walkCommand = g_walk_cmd.load();

    if (walkCommand) {
        g_walk_cmd = false;

        // 1. 抢占控制权
        g_is_moving = true; 

        if (is_downslopes_walk_first_step) {
            is_downslopes_walk_first_step = 0;
            std::cout << ">>> 执行第一步 (First Step)..." << std::endl;
            int row = downslopes_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_sup = downslopes_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0);
                float t_knee_sup = downslopes_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0);
                float t_ankle_sup = -downslopes_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0);
                float t_hip_sw = downslopes_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0);
                float t_knee_sw = downslopes_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0);
                float t_ankle_sw = -downslopes_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_sup, t_knee_sup, t_ankle_sup, t_hip_sw, t_knee_sw, t_ankle_sw);
                
                // 同步全局位置
                g_last_hip_left = t_hip_sup; g_last_knee_left = t_knee_sup; g_last_ankle_left = t_ankle_sup;
                g_last_hip_right = t_hip_sw; g_last_knee_right = t_knee_sw; g_last_ankle_right = t_ankle_sw;
            }
            std::cout << ">>> 第一步完成" << std::endl;
        }
        else if (!downslopes_walk_left_leg_swing) {
            downslopes_walk_left_leg_swing = 1;
            std::cout << ">>> 迈左脚 (Left Step)..." << std::endl;
            int row = downslopes_walk_dataProcessor.hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_l = downslopes_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_l = downslopes_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_l = -downslopes_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                float t_hip_r = downslopes_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_r = downslopes_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_r = -downslopes_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 同步全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈左脚完成" << std::endl;
        }
        else if (downslopes_walk_left_leg_swing) { 
            downslopes_walk_left_leg_swing = 0;
            std::cout << ">>> 迈右脚 (Right Step)..." << std::endl;
            int row = downslopes_walk_dataProcessor.hip_support_joint_angles.rows();
            
            for (int i = 0; i < row; i++) {
                float t_hip_l = downslopes_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_l = downslopes_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_l = -downslopes_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                float t_hip_r = downslopes_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_r = downslopes_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_r = -downslopes_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 同步全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈右脚完成" << std::endl;
        }

        // 2. 释放控制权
        g_is_moving = false; 
    }
}

// checkConditon 保持不变，包含收腿逻辑
unsigned int checkConditonOfDownSlopesWalkState(void)
{
    UserMode mode = static_cast<UserMode>(g_user_mode.load());

    if (mode == UserMode::DOWNSLOPES) {
        return WALK_FSM_ID_NONE;
    }

    // === 切换模式：执行收腿 ===
    std::cout << ">>> [Switch] 检测到模式切换请求: " << (int)mode << "，执行下斜坡收腿..." << std::endl;

    g_is_moving = true;
    int row = downslopes_walk_dataProcessor.last_step_hip_support_joint_angles.rows();
            
    if (downslopes_walk_left_leg_swing == 1) {
        for (int i = 0; i < row; i++) {
            float t_hip_l = downslopes_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_l = downslopes_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_l = -downslopes_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            float t_hip_r = downslopes_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_r = downslopes_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_r = -downslopes_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    } 
    else {
        for (int i = 0; i < row; i++) {
            float t_hip_l = downslopes_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_l = downslopes_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_l = -downslopes_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            float t_hip_r = downslopes_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_r = downslopes_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_r = -downslopes_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    }

    is_downslopes_walk_first_step = true; 
    downslopes_walk_left_leg_swing = 0; 
    g_is_moving = false;

    switch (mode) {
        case UserMode::NORMAL_WALK:     return WALK_FSM_ID_NORMAL_WALK;
        case UserMode::DOUBLE_STANCE:   return WALK_FSM_ID_DOUBLE_STANCE;
        case UserMode::UPSTAIRS:        return WALK_FSM_ID_UPSTAIRS_WALK;
        case UserMode::DOWNSTAIRS:      return WALK_FSM_ID_DOWNSTAIRS_WALK;
        case UserMode::UPSLOPES:        return WALK_FSM_ID_UPSLOPES_WALK;
        case UserMode::STEPPING_STONES: return WALK_FSM_ID_STEPPINGSTONES_WALK;
        default: return WALK_FSM_ID_NONE;
    }
}