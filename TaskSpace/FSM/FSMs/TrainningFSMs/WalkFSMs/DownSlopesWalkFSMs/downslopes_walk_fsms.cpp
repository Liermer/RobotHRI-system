#include "FSM_config.hpp"
#include "FSM.hpp"
#include "walk_fsms.hpp"
#include "downslopes_walk_fsms.hpp"
#include "mujoco_shared.hpp"

FSMState g_downslopes_walk_state = {0};
FSM g_downslopes_walk_fsms = {0};

static void showDownSlopesWalkFSMs()
{
    showFSM(&g_downslopes_walk_fsms);
}

void initialDownSlopesWalkState(void)
{
    initializeFSM(&g_downslopes_walk_fsms, "DownSlopesWalkFSMs");
    g_downslopes_walk_state.showFSMs = showDownSlopesWalkFSMs;
}

void intoDownSlopesWalkState(void)
{
}

void exitDownSlopesWalkState(void)
{
}

unsigned int checkConditonOfDownSlopesWalkState(void)
{
    printf("checking condition of downslopes walk state...\n");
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

void runDownSlopesWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running downslopes walk fsms...\n");
    #endif
}
