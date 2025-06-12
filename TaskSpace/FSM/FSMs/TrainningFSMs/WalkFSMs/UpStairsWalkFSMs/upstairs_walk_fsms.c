#include "FSM_config.h"
#include "FSM.h"
#include "upstairs_walk_fsms.h"

FSMState g_upstairs_walk_state = {0};
FSM g_upstairs_walk_fsms = {0};

static void showUpStairsWalkFSMs()
{
    showFSM(&g_upstairs_walk_fsms);
}

void initialUpStairsWalkState(void)
{
    initializeFSM(&g_upstairs_walk_fsms, "UpStairsWalkFSMs");
    g_upstairs_walk_state.showFSMs = showUpStairsWalkFSMs;
}

void intoUpStairsWalkState(void)
{
}

void exitUpStairsWalkState(void)
{
}

unsigned int checkConditonOfUpStairsWalkState(void)
{
        return 0;
}

void runUpStairsWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running upstairs walk fsms...\n");
    #endif
}
