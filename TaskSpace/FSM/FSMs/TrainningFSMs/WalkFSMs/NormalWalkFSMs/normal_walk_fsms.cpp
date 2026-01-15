#include "FSM_config.hpp"
#include "FSM.hpp"
#include "normal_walk_fsms.hpp"
#include <iostream>

FSMState g_normal_walk_state = {0};
FSM g_normal_walk_fsms = {0};

CSV2Eigen::DataProcessor normal_walk_dataProcessor("/home/zxh/zxh/RobotHRI-Simulation/TaskSpace/FSM/FSMs/TrainningFSMs/WalkFSMs/NormalWalkFSMs/normal_walk_joint_data/");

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

    normal_walk_dataProcessor.first_step_hip_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_hip_support_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.first_step_knee_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_knee_support_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.first_step_ankle_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_ankle_support_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.first_step_hip_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_hip_swing_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.first_step_knee_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_knee_swing_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.first_step_ankle_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "first_step_ankle_swing_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.hip_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "hip_support_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.knee_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "knee_support_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.ankle_support_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "ankle_support_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.hip_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "hip_swing_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.knee_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "knee_swing_joint_angle.csv")*180.0/3.14;
    normal_walk_dataProcessor.ankle_swing_joint_angles = CSV2Eigen::loadCSV(normal_walk_dataProcessor.getCsvPath() + "ankle_swing_joint_angle.csv")*180.0/3.14;
    
    // printf("数据加载成功！\n");
    // std::cout << "矩阵大小: " << normal_walk_dataProcessor.first_step_hip_support_joint_angles.rows() << "x" << normal_walk_dataProcessor.first_step_hip_support_joint_angles.cols() << std::endl;

    // printf("矩阵大小: %dx%d\n", 
    //    normal_walk_dataProcessor.first_step_hip_support_joint_angles.rows(),
    //    normal_walk_dataProcessor.first_step_hip_support_joint_angles.cols());

    // printf("数据加载完成！\n");

}

void intoNormalWalkState(void)
{
    bool walkCommand = MujocoShared::getWalkCommandRef();

    if (walkCommand) {
        if (is_normal_walk_first_step) {
            is_normal_walk_first_step = 0;
            std::cout << "进入正常行走状态的第一步，执行行走命令" << std::endl;
            int row = normal_walk_dataProcessor.first_step_hip_support_joint_angles.rows();

            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -normal_walk_dataProcessor.first_step_hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", normal_walk_dataProcessor.first_step_knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", -normal_walk_dataProcessor.first_step_ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -normal_walk_dataProcessor.first_step_hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", normal_walk_dataProcessor.first_step_knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", -normal_walk_dataProcessor.first_step_ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "第一步行走完成" << std::endl;
        }
        else if (!normal_walk_left_leg_swing) {
            normal_walk_left_leg_swing = 1;
            std::cout << "执行正常行走状态的迈左脚" << std::endl;
            int row = normal_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -normal_walk_dataProcessor.hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", normal_walk_dataProcessor.knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", -normal_walk_dataProcessor.ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -normal_walk_dataProcessor.hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", normal_walk_dataProcessor.knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", -normal_walk_dataProcessor.ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "完成一步迈左脚" << std::endl;
        }
        else if (normal_walk_left_leg_swing) { 
            normal_walk_left_leg_swing = 0;
            std::cout << "执行正常行走状态的迈右脚" << std::endl;
            int row = normal_walk_dataProcessor.hip_support_joint_angles.rows();
            for (int i = 0; i < row; i++) {
                g_mujoco_shared.setJointDeg("pos_EL_hip_joint", -normal_walk_dataProcessor.hip_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_knee_joint", normal_walk_dataProcessor.knee_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", -normal_walk_dataProcessor.ankle_support_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_hip_joint", -normal_walk_dataProcessor.hip_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_knee_joint", normal_walk_dataProcessor.knee_swing_joint_angles(i, 0));
                g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", -normal_walk_dataProcessor.ankle_swing_joint_angles(i, 0));
                usleep(1000);
            }
            std::cout << "完成一步迈右脚" << std::endl;
        }
    }
}

void exitNormalWalkState(void)
{
}

unsigned int checkConditonOfNormalWalkState(void)
{
    // printf("checking condition of normal walk state...\n");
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

void runNormalWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running normal walk fsms...\n");
    #endif
}
