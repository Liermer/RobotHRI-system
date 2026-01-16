#include "FSM_config.hpp"
#include "FSM.hpp"
#include "normal_walk_fsms.hpp"
#include <iostream>
#include "../../CSV2Eigen/CSV2Eigen.hpp"
#include "motor_connection.hpp" 
#include <Eigen/Dense>
#include <filesystem>
#include <string>

FSMState g_normal_walk_state = {0};
FSM g_normal_walk_fsms = {0};


static std::string this_dir() {
    namespace fs = std::filesystem;
    return fs::path(__FILE__).parent_path().string();
}

CSV2Eigen::DataProcessor normal_walk_dataProcessor(
    (std::filesystem::path(this_dir()) / "normal_walk_joint_data").string() + "/"
);

bool is_normal_walk_first_step = true; 
bool normal_walk_left_leg_swing = 0;

static void showNormalWalkFSMs()
{
    showFSM(&g_normal_walk_fsms);
}

void initialNormalWalkState(void)
{
    initializeFSM(&g_normal_walk_fsms, "NormalWalkFSMs");
    g_normal_walk_state.showFSMs = showNormalWalkFSMs;

    // 加载数据 (保持原样，注意不要乘 180/3.14)
    normal_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv");
    normal_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv");
    normal_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv");
    normal_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv");
    normal_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv");
    normal_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv");
    
    normal_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv");
    normal_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv");
    normal_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv");
    normal_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv");
    normal_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv");
    normal_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv");

    normal_walk_dataProcessor.last_step_hip_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "last_step_hip_support_joint_angle.csv");
    normal_walk_dataProcessor.last_step_knee_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "last_step_knee_support_joint_angle.csv");
    normal_walk_dataProcessor.last_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "last_step_ankle_support_joint_angle.csv");
    normal_walk_dataProcessor.last_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "last_step_hip_swing_joint_angle.csv");
    normal_walk_dataProcessor.last_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "last_step_knee_swing_joint_angle.csv");
    normal_walk_dataProcessor.last_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "last_step_ankle_swing_joint_angle.csv");
}

// 这里的代码只在刚切换到 NormalWalk 时执行一次
void intoNormalWalkState(void)
{
    std::cout << ">>> [FSM] 已进入 Normal Walk，等待指令 (↑)..." << std::endl;
}

void exitNormalWalkState(void)
{
}

// 【关键】把走路逻辑移到这里！这个函数会被循环调用
void runNormalWalkState(void)
{
    // 检测是否有行走指令
    bool walkCommand = g_walk_cmd.load();

    if (walkCommand) {
        g_walk_cmd = false; // 消费指令

        // 1. 抢占控制权
        g_is_moving = true; 

        if (is_normal_walk_first_step) {
            is_normal_walk_first_step = 0;
            std::cout << ">>> 执行第一步 (First Step)..." << std::endl;
            int row = normal_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_sup = normal_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0);
                float t_knee_sup = normal_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0);
                float t_ankle_sup = -normal_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0);
                float t_hip_sw = normal_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0);
                float t_knee_sw = normal_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0);
                float t_ankle_sw = -normal_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0);

                motor_state_send(t_hip_sup, t_knee_sup, t_ankle_sup, t_hip_sw, t_knee_sw, t_ankle_sw);
                
                // 更新全局位置
                g_last_hip_left = t_hip_sup; g_last_knee_left = t_knee_sup; g_last_ankle_left = t_ankle_sup;
                g_last_hip_right = t_hip_sw; g_last_knee_right = t_knee_sw; g_last_ankle_right = t_ankle_sw;
            }
            std::cout << ">>> 第一步完成" << std::endl;
        }
        else if (!normal_walk_left_leg_swing) {
            normal_walk_left_leg_swing = 1;
            std::cout << ">>> 迈左脚 (Left Step)..." << std::endl;
            int row = normal_walk_dataProcessor.hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                float t_hip_l = normal_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_l = normal_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_l = -normal_walk_dataProcessor.ankle_swing_joint_angles(i, 0);
                
                float t_hip_r = normal_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_r = normal_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_r = -normal_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);

                // 更新全局位置
                g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
                g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
            }
            std::cout << ">>> 迈左脚完成" << std::endl;
        }
        else if (normal_walk_left_leg_swing) { 
            normal_walk_left_leg_swing = 0;
            std::cout << ">>> 迈右脚 (Right Step)..." << std::endl;
            int row = normal_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                float t_hip_l = normal_walk_dataProcessor.hip_support_joint_angles(i, 0);
                float t_knee_l = normal_walk_dataProcessor.knee_support_joint_angles(i, 0);
                float t_ankle_l = -normal_walk_dataProcessor.ankle_support_joint_angles(i, 0);

                float t_hip_r = normal_walk_dataProcessor.hip_swing_joint_angles(i, 0);
                float t_knee_r = normal_walk_dataProcessor.knee_swing_joint_angles(i, 0);
                float t_ankle_r = -normal_walk_dataProcessor.ankle_swing_joint_angles(i, 0);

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

unsigned int checkConditonOfNormalWalkState(void)
{
    UserMode mode = static_cast<UserMode>(g_user_mode.load());
    
    // 如果模式没变，保持当前状态
    // 返回 NONE，FSM 就会一直调用 runNormalWalkState
    if (mode == UserMode::NORMAL_WALK) {
        return WALK_FSM_ID_NONE;
    }

    // === 切换模式：执行收腿 ===
    std::cout << ">>> [Switch] 检测到模式切换请求: " << (int)mode << std::endl;
    
    g_is_moving = true;
    int row = normal_walk_dataProcessor.last_step_hip_support_joint_angles.rows();

    if (normal_walk_left_leg_swing == 1) {
        // 刚迈完左脚 -> 收右脚
        for (int i = 0; i < row; i++) {
            float t_hip_l = normal_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_l = normal_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_l = -normal_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            float t_hip_r = normal_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_r = normal_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_r = -normal_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    } 
    else {
        // 刚迈完右脚 -> 收左脚
        for (int i = 0; i < row; i++) {
            float t_hip_l = normal_walk_dataProcessor.last_step_hip_swing_joint_angles(i, 0);
            float t_knee_l = normal_walk_dataProcessor.last_step_knee_swing_joint_angles(i, 0);
            float t_ankle_l = -normal_walk_dataProcessor.last_step_ankle_swing_joint_angles(i, 0);

            float t_hip_r = normal_walk_dataProcessor.last_step_hip_support_joint_angles(i, 0);
            float t_knee_r = normal_walk_dataProcessor.last_step_knee_support_joint_angles(i, 0);
            float t_ankle_r = -normal_walk_dataProcessor.last_step_ankle_support_joint_angles(i, 0);

            motor_state_send(t_hip_l, t_knee_l, t_ankle_l, t_hip_r, t_knee_r, t_ankle_r);
            g_last_hip_left = t_hip_l; g_last_knee_left = t_knee_l; g_last_ankle_left = t_ankle_l;
            g_last_hip_right = t_hip_r; g_last_knee_right = t_knee_r; g_last_ankle_right = t_ankle_r;
        }
    }

    is_normal_walk_first_step = true; 
    normal_walk_left_leg_swing = 0; 
    g_is_moving = false;

    switch (mode) {
        case UserMode::DOUBLE_STANCE:   return WALK_FSM_ID_DOUBLE_STANCE;
        case UserMode::UPSTAIRS:        return WALK_FSM_ID_UPSTAIRS_WALK;
        case UserMode::DOWNSTAIRS:      return WALK_FSM_ID_DOWNSTAIRS_WALK;
        case UserMode::UPSLOPES:        return WALK_FSM_ID_UPSLOPES_WALK;
        case UserMode::DOWNSLOPES:      return WALK_FSM_ID_DOWNSLOPES_WALK;
        case UserMode::STEPPING_STONES: return WALK_FSM_ID_STEPPINGSTONES_WALK;
        default: return WALK_FSM_ID_NONE;
    }
}