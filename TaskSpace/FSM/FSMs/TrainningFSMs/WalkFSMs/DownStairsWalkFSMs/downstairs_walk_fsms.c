#include "FSM_config.h"
#include "FSM.h"
#include "downstairs_walk_fsms.h"

FSMState g_downstairs_walk_state = {0};
FSM g_downstairs_walk_fsms = {0};

static void showDownStairsWalkFSMs()
{
    showFSM(&g_downstairs_walk_fsms);
}

void initialDownStairsWalkState(void)
{
    initializeFSM(&g_downstairs_walk_fsms, "DownStairsWalkFSMs");
    g_downstairs_walk_state.showFSMs = showDownStairsWalkFSMs;
}

void intoDownStairsWalkState(void)
{
}

void exitDownStairsWalkState(void)
{
}

unsigned int checkConditonOfDownStairsWalkState(void)
{
        return 0;
}

void runDownStairsWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running downstairs walk fsms...\n");
    #endif
}
