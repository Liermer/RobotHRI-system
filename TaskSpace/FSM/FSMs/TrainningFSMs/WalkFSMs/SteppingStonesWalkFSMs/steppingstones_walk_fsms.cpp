#include "FSM_config.hpp"
#include "FSM.hpp"
#include "walk_fsms.hpp"
#include "steppingstones_walk_fsms.hpp"
#include <iostream>
// #include "mujoco_shared.hpp"
#include "../../../../../../ExecutiveSpace/motor_connection.hpp"

FSMState g_steppingstones_walk_state = {0};
FSM g_steppingstones_walk_fsms = {0};

static void showSteppingStonesWalkFSMs()
{
    showFSM(&g_steppingstones_walk_fsms);
}

void initialSteppingStonesWalkState(void)
{
    initializeFSM(&g_steppingstones_walk_fsms, "SteppingStonesWalkFSMs");
    g_steppingstones_walk_state.showFSMs = showSteppingStonesWalkFSMs;
}

void intoSteppingStonesWalkState(void)
{
}

void exitSteppingStonesWalkState(void)
{
}

unsigned int checkConditonOfSteppingStonesWalkState(void)
{
    printf("checking condition of steppingstones walk state...\n");
    UserMode mode = static_cast<UserMode>(g_user_mode.load());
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

void runSteppingStonesWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running steppingstones walk fsms...\n");
    #endif
}
