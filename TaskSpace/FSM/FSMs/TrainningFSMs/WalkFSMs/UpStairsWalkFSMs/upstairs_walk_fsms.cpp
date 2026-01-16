#include "FSM_config.hpp"
#include "FSM.hpp"
#include "upstairs_walk_fsms.hpp"
#include "../../CSV2Eigen/CSV2Eigen.hpp"
#include <iostream>
#include "motor_connection.hpp" 
#include <Eigen/Dense>
#include <filesystem>
#include <string>

FSMState g_upstairs_walk_state = {0};
FSM g_upstairs_walk_fsms = {0};

static std::string this_dir() {
    namespace fs = std::filesystem;
    return fs::path(__FILE__).parent_path().string();
}

CSV2Eigen::DataProcessor upstairs_walk_dataProcessor(
    (std::filesystem::path(this_dir()) / "upstairs_walk_joint_data").string() + "/"
);

bool is_upstairs_walk_first_step = true; 
bool upstairs_walk_left_leg_swing = 0;

static void showUpStairsWalkFSMs()
{
    showFSM(&g_upstairs_walk_fsms);
}

void initialUpStairsWalkState(void)
{
    initializeFSM(&g_upstairs_walk_fsms, "UpStairsWalkFSMs");
    g_upstairs_walk_state.showFSMs = showUpStairsWalkFSMs;

    // 加载数据 (保持原样，不要乘 180/3.14)
    upstairs_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv");
    upstairs_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv");
    upstairs_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv");
    upstairs_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv");
    upstairs_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv");
    upstairs_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv");
    
    upstairs_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv");
    upstairs_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv");
    upstairs_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv");
    upstairs_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv");
    upstairs_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv");
    upstairs_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv");

    upstairs_walk_dataProcessor.last_step_hip_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "last_step_hip_support_joint_angle.csv");
    upstairs_walk_dataProcessor.last_step_knee_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "last_step_knee_support_joint_angle.csv");
    upstairs_walk_dataProcessor.last_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "last_step_ankle_support_joint_angle.csv");
    upstairs_walk_dataProcessor.last_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "last_step_hip_swing_joint_angle.csv");
    upstairs_walk_dataProcessor.last_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "last_step_knee_swing_joint_angle.csv");
    upstairs_walk_dataProcessor.last_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "last_step_ankle_swing_joint_angle.csv");
}

void intoUpStairsWalkState(void)
{
    std::cout << ">>> [FSM] 进入上楼梯模式 (等待指令...)" << std::endl;
}

void exitUpStairsWalkState(void)
{
}

// 【关键修改】 所有的执行逻辑都移动到 runState 中！
void runUpStairsWalkState(void)
{
    bool walkCommand = g_walk_cmd.load();

    if (walkCommand) {
        g_walk_cmd = false; // 消费指令

        // 1. 抢占控制权
        g_is_moving = true; 

        if (is_upstairs_walk_first_step) {
            is_upstairs_walk_first_step = 0;
            std::cout << ">>> 执行第一步 (First Step)..." << std::endl;
            int row = upstairs_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_sup = upstairs_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0);
                float t_knee_sup = upstairs_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0);
                float t_ankle_sup = -upstairs_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0);
                float t_hip_sw = upstairs_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0);
                float t_knee_sw = upstairs_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0);
                float t_ankle_sw = -upstairs_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_sup, t_knee_sup, t_ankle_sup, t_hip_sw, t_knee_sw, t_ankle_sw);
                
                // 更新全局位置
                g_last_hip_left = t_hip_sup; g_last_knee_left = t_knee_sup; g_last_ankle_left = t_ankle_sup;
                g_last_hip_right = t_hip_sw; g_last_knee_right = t_knee_sw; g_last_ankle_right = t_ankle_sw;
            }
            std::cout << ">>> 第一步完成" << std::endl;
        }
        else if (!upstairs_walk_left_leg_swing) {
            upstairs_walk_left_leg_swing = 1;
            std::cout << ">>> 迈左脚 (Left Step)..." << std::endl;
            int row = upstairs_walk_dataProcessor.hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_l = upstairs_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_l = upstairs_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_l = -upstairs_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                float t_hip_r = upstairs_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_r = upstairs_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_r = -upstairs_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 更新全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈左脚完成" << std::endl;
        }
        else if (upstairs_walk_left_leg_swing) { 
            upstairs_walk_left_leg_swing = 0;
            std::cout << ">>> 迈右脚 (Right Step)..." << std::endl;
            int row = upstairs_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                float t_hip_l = upstairs_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_l = upstairs_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_l = -upstairs_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                float t_hip_r = upstairs_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_r = upstairs_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_r = -upstairs_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 更新全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈右脚完成" << std::endl;
        }

        // 2. 释放控制权
        g_is_moving = false; 
    }
}

unsigned int checkConditonOfUpStairsWalkState(void)
{
    UserMode mode = static_cast<UserMode>(g_user_mode.load());

    // 1. 如果模式没变，保持当前状态
    if (mode == UserMode::UPSTAIRS) {
        return WALK_FSM_ID_NONE;
    }

    // === 切换模式：执行收腿 ===
    std::cout << ">>> [Switch] 检测到模式切换请求: " << (int)mode << "，执行上楼梯收腿..." << std::endl;

    g_is_moving = true;
    int row = upstairs_walk_dataProcessor.last_step_hip_support_joint_angles.rows();
            
    if (upstairs_walk_left_leg_swing == 1) {
        // 刚迈完左脚 -> 收右脚
        for (int i = 0; i < row; i++) {
            float t_hip_l = upstairs_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_l = upstairs_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_l = -upstairs_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            float t_hip_r = upstairs_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_r = upstairs_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_r = -upstairs_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    } 
    else {
        // 刚迈完右脚 -> 收左脚
        for (int i = 0; i < row; i++) {
            float t_hip_l = upstairs_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_l = upstairs_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_l = -upstairs_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            float t_hip_r = upstairs_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_r = upstairs_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_r = -upstairs_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    }

    is_upstairs_walk_first_step = true; 
    upstairs_walk_left_leg_swing = 0; 
    g_is_moving = false;

    switch (mode) {
        case UserMode::NORMAL_WALK:     return WALK_FSM_ID_NORMAL_WALK;
        case UserMode::DOUBLE_STANCE:   return WALK_FSM_ID_DOUBLE_STANCE;
        case UserMode::DOWNSTAIRS:      return WALK_FSM_ID_DOWNSTAIRS_WALK;
        case UserMode::UPSLOPES:        return WALK_FSM_ID_UPSLOPES_WALK;
        case UserMode::DOWNSLOPES:      return WALK_FSM_ID_DOWNSLOPES_WALK;
        case UserMode::STEPPING_STONES: return WALK_FSM_ID_STEPPINGSTONES_WALK;
        default: return WALK_FSM_ID_NONE;
    }
}