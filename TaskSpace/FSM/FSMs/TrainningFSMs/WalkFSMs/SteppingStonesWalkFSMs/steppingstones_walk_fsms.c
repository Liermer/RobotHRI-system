#include "FSM_config.h"
#include "FSM.h"
#include "steppingstones_walk_fsms.h"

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
        return 0;
}

void runSteppingStonesWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running steppingstones walk fsms...\n");
    #endif
}
