#include "FSM_config.hpp"
#include "FSM.hpp"
#include "upslopes_walk_fsms.hpp"
#include <iostream>

FSMState g_upslopes_walk_state = {0};
FSM g_upslopes_walk_fsms = {0};

CSV2Eigen::DataProcessor upslopes_walk_dataProcessor("/home/zxh/zxh/RobotHRI-Simulation/TaskSpace/FSM/FSMs/TrainningFSMs/WalkFSMs/UpSlopesWalkFSMs/upslopes_walk_joint_data/");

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

    upslopes_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv")*180.0/3.14;
    
    upslopes_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv")*180.0/3.14;
    upslopes_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(upslopes_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv")*180.0/3.14;
}

void intoUpSlopesWalkState(void)
{
    bool walkCommand = MujocoShared::getWalkCommandRef();

    if (walkCommand) {
        if (is_upslopes_walk_first_step) {
            is_upslopes_walk_first_step = 0;
            std::cout << "进入正常行走状态的第一步，执行行走命令" << std::endl;
            int row = upslopes_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -upslopes_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", upslopes_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", upslopes_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -upslopes_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", upslopes_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", upslopes_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "第一步行走完成" << std::endl;
        }
        else if (!upslopes_walk_left_leg_swing) {
            upslopes_walk_left_leg_swing = 1;
            std::cout << "执行正常行走状态的迈左脚" << std::endl;
            int row = upslopes_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -upslopes_walk_dataProcessor.hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", upslopes_walk_dataProcessor.knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", upslopes_walk_dataProcessor.ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -upslopes_walk_dataProcessor.hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", upslopes_walk_dataProcessor.knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", upslopes_walk_dataProcessor.ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "完成一步迈左脚" << std::endl;
        }
        else if (upslopes_walk_left_leg_swing) { 
            upslopes_walk_left_leg_swing = 0;
            std::cout << "执行正常行走状态的迈右脚" << std::endl;
            int row = upslopes_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -upslopes_walk_dataProcessor.hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", upslopes_walk_dataProcessor.knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", upslopes_walk_dataProcessor.ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -upslopes_walk_dataProcessor.hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", upslopes_walk_dataProcessor.knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", upslopes_walk_dataProcessor.ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "完成一步迈右脚" << std::endl;
        }
    }
}

void exitUpSlopesWalkState(void)
{
}

unsigned int checkConditonOfUpSlopesWalkState(void)
{
    UserMode mode = MujocoShared::getUserMode();
    switch (mode) {
        case UserMode::NORMAL_WALK:
            return WALK_FSM_ID_NORMAL_WALK;

        case UserMode::DOUBLE_STANCE:
            return WALK_FSM_ID_DOUBLE_STANCE;
            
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
            std::cerr << "Unknown user mode: " << static_cast<int>(mode) << std::endl;
            return WALK_FSM_ID_NONE;
    }
    // /*keep current state*/
	return WALK_FSM_ID_NONE;
}

void runUpSlopesWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running upslopes walk fsms...\n");
    #endif
}
