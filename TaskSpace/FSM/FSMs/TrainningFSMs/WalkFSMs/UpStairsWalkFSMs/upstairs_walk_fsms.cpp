#include "FSM_config.hpp"
#include "FSM.hpp"
#include "upstairs_walk_fsms.hpp"
#include <iostream>

FSMState g_upstairs_walk_state = {0};
FSM g_upstairs_walk_fsms = {0};

CSV2Eigen::DataProcessor upstairs_walk_dataProcessor("/home/zxh/zxh/RobotHRI-Simulation/TaskSpace/FSM/FSMs/TrainningFSMs/WalkFSMs/UpStairsWalkFSMs/upstairs_walk_joint_data/");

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

    upstairs_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv")*180.0/3.14;
    upstairs_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(upstairs_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv")*180.0/3.14;
}

void intoUpStairsWalkState(void)
{
    bool walkCommand = MujocoShared::getWalkCommandRef();

    if (walkCommand) {
        if (is_upstairs_walk_first_step) {
            is_upstairs_walk_first_step = 0;
            std::cout << "进入正常行走状态的第一步，执行行走命令" << std::endl;
            int row = upstairs_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -upstairs_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", upstairs_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", -upstairs_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -upstairs_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", upstairs_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", -upstairs_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "第一步行走完成" << std::endl;
        }
        else if (!upstairs_walk_left_leg_swing) {
            upstairs_walk_left_leg_swing = 1;
            std::cout << "执行上楼梯状态的迈左脚" << std::endl;
            int row = upstairs_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -upstairs_walk_dataProcessor.hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", upstairs_walk_dataProcessor.knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", -upstairs_walk_dataProcessor.ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -upstairs_walk_dataProcessor.hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", upstairs_walk_dataProcessor.knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", -upstairs_walk_dataProcessor.ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "完成一步迈左脚" << std::endl;
        }
        else if (upstairs_walk_left_leg_swing) { 
            upstairs_walk_left_leg_swing = 0;
            std::cout << "执行上楼梯状态的迈右脚" << std::endl;
            int row = upstairs_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -upstairs_walk_dataProcessor.hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", upstairs_walk_dataProcessor.knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", -upstairs_walk_dataProcessor.ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -upstairs_walk_dataProcessor.hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", upstairs_walk_dataProcessor.knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", -upstairs_walk_dataProcessor.ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "完成一步迈右脚" << std::endl;
        }
    }
}

void exitUpStairsWalkState(void)
{
}

unsigned int checkConditonOfUpStairsWalkState(void)
{
    // printf("checking condition of upstairs walk state...\n");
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

void runUpStairsWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running upstairs walk fsms...\n");
    #endif
}
