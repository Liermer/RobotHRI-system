#include "FSM_config.hpp"
#include "FSM.hpp"
#include "walk_fsms.hpp"
#include "downstairs_walk_fsms.hpp"
#include "../../CSV2Eigen/CSV2Eigen.hpp"
#include "motor_connection.hpp" // 【关键】确保包含
#include <iostream>
#include <Eigen/Dense>
#include <filesystem>
#include <string>

FSMState g_downstairs_walk_state = {0};
FSM g_downstairs_walk_fsms = {0};

static std::string this_dir() {
    namespace fs = std::filesystem;
    return fs::path(__FILE__).parent_path().string();
}

CSV2Eigen::DataProcessor downstairs_walk_dataProcessor(
    (std::filesystem::path(this_dir()) / "downstairs_walk_joint_data").string() + "/"
);

bool is_downstairs_walk_first_step = true; 
bool downstairs_walk_left_leg_swing = 0;

static void showDownStairsWalkFSMs()
{
    showFSM(&g_downstairs_walk_fsms);
}

void initialDownStairsWalkState(void)
{
    initializeFSM(&g_downstairs_walk_fsms, "DownStairsWalkFSMs");
    g_downstairs_walk_state.showFSMs = showDownStairsWalkFSMs;

    // 加载数据 (保持原样)
    downstairs_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv");
    downstairs_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv");
    downstairs_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv");
    downstairs_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv");
    downstairs_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv");
    downstairs_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv");
    
    downstairs_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv");
    downstairs_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv");
    downstairs_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv");
    downstairs_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv");
    downstairs_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv");
    downstairs_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv");

    downstairs_walk_dataProcessor.last_step_hip_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "last_step_hip_support_joint_angle.csv");
    downstairs_walk_dataProcessor.last_step_knee_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "last_step_knee_support_joint_angle.csv");
    downstairs_walk_dataProcessor.last_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "last_step_ankle_support_joint_angle.csv");
    downstairs_walk_dataProcessor.last_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "last_step_hip_swing_joint_angle.csv");
    downstairs_walk_dataProcessor.last_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "last_step_knee_swing_joint_angle.csv");
    downstairs_walk_dataProcessor.last_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(downstairs_walk_dataProcessor.getCsvPath() + "last_step_ankle_swing_joint_angle.csv");
}

// 【修改 1】 into 只做状态提示
void intoDownStairsWalkState(void)
{
    std::cout << ">>> [FSM] 进入下楼梯模式 (等待指令...)" << std::endl;
}

void exitDownStairsWalkState(void)
{
}

// 【修改 2】 逻辑移入 runState
void runDownStairsWalkState(void)
{
    bool walkCommand = g_walk_cmd.load();

    if (walkCommand) {
        g_walk_cmd = false;

        // 1. 抢占控制权
        g_is_moving = true; 

        if (is_downstairs_walk_first_step) {
            is_downstairs_walk_first_step = 0;
            std::cout << ">>> 执行第一步 (First Step)..." << std::endl;
            int row = downstairs_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_sup = downstairs_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0);
                float t_knee_sup = downstairs_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0);
                float t_ankle_sup = -downstairs_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0);
                float t_hip_sw = downstairs_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0);
                float t_knee_sw = downstairs_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0);
                float t_ankle_sw = -downstairs_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_sup, t_knee_sup, t_ankle_sup, t_hip_sw, t_knee_sw, t_ankle_sw);
                
                // 同步全局位置
                g_last_hip_left = t_hip_sup; g_last_knee_left = t_knee_sup; g_last_ankle_left = t_ankle_sup;
                g_last_hip_right = t_hip_sw; g_last_knee_right = t_knee_sw; g_last_ankle_right = t_ankle_sw;
            }
            std::cout << ">>> 第一步完成" << std::endl;
        }
        else if (!downstairs_walk_left_leg_swing) {
            downstairs_walk_left_leg_swing = 1;
            std::cout << ">>> 迈左脚 (Left Step)..." << std::endl;
            int row = downstairs_walk_dataProcessor.hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_l = downstairs_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_l = downstairs_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_l = -downstairs_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                float t_hip_r = downstairs_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_r = downstairs_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_r = -downstairs_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 同步全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈左脚完成" << std::endl;
        }
        else if (downstairs_walk_left_leg_swing) { 
            downstairs_walk_left_leg_swing = 0;
            std::cout << ">>> 迈右脚 (Right Step)..." << std::endl;
            int row = downstairs_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                float t_hip_l = downstairs_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_l = downstairs_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_l = -downstairs_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                float t_hip_r = downstairs_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_r = downstairs_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_r = -downstairs_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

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

// 【修改 3】 checkConditon 包含收腿逻辑
unsigned int checkConditonOfDownStairsWalkState(void)
{
    UserMode mode = static_cast<UserMode>(g_user_mode.load());

    // 1. 如果模式没变，保持当前状态
    if (mode == UserMode::DOWNSTAIRS) {
        return WALK_FSM_ID_NONE;
    }

    // === 切换模式：执行收腿 ===
    std::cout << ">>> [Switch] 检测到模式切换请求: " << (int)mode << "，执行下楼梯收腿..." << std::endl;

    g_is_moving = true;
    int row = downstairs_walk_dataProcessor.last_step_hip_support_joint_angles.rows();
            
    if (downstairs_walk_left_leg_swing == 1) {
        for (int i = 0; i < row; i++) {
            float t_hip_l = downstairs_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_l = downstairs_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_l = -downstairs_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            float t_hip_r = downstairs_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_r = downstairs_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_r = -downstairs_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    } 
    else {
        for (int i = 0; i < row; i++) {
            float t_hip_l = downstairs_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_l = downstairs_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_l = -downstairs_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            float t_hip_r = downstairs_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_r = downstairs_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_r = -downstairs_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    }

    is_downstairs_walk_first_step = true; 
    downstairs_walk_left_leg_swing = 0; 
    g_is_moving = false;

    switch (mode) {
        case UserMode::NORMAL_WALK:     return WALK_FSM_ID_NORMAL_WALK;
        case UserMode::DOUBLE_STANCE:   return WALK_FSM_ID_DOUBLE_STANCE;
        case UserMode::UPSTAIRS:        return WALK_FSM_ID_UPSTAIRS_WALK;
        case UserMode::UPSLOPES:        return WALK_FSM_ID_UPSLOPES_WALK;
        case UserMode::DOWNSLOPES:      return WALK_FSM_ID_DOWNSLOPES_WALK;
        case UserMode::STEPPING_STONES: return WALK_FSM_ID_STEPPINGSTONES_WALK;
        default: return WALK_FSM_ID_NONE;
    }
}