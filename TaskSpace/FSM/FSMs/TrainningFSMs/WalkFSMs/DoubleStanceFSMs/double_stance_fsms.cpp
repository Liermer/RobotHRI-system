#include "FSM_config.hpp"
#include "FSM.hpp"
#include "walk_fsms.hpp"
#include "double_stance_fsms.hpp"
#include "mujoco_shared.hpp"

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

void intoDoubleStanceState(void)
{
    bool walkCommand = MujocoShared::getWalkCommandRef();

    if (walkCommand) {
        g_mujoco_shared.setJointDeg("pos_ER_hip_joint", 0.0);
        g_mujoco_shared.setJointDeg("pos_ER_knee_joint", 0.0);
        g_mujoco_shared.setJointDeg("pos_ER_ankle_joint", 0.0);
        g_mujoco_shared.setJointDeg("pos_EL_hip_joint", 0.0);
        g_mujoco_shared.setJointDeg("pos_EL_knee_joint", 0.0);
        g_mujoco_shared.setJointDeg("pos_EL_ankle_joint", 0.0);
        // usleep(20000);
    }
    
}

void exitDoubleStanceState(void)
{
}

unsigned int checkConditonOfDoubleStanceState(void)
{
    // printf("checking condition of double stance state...\n");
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

void runDoubleStanceState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running double stance fsms...\n");
    #endif
}
