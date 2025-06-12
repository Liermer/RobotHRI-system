#include "FSM_config.h"
#include "FSM.h"
#include "upslopes_walk_fsms.h"

FSMState g_upslopes_walk_state = {0};
FSM g_upslopes_walk_fsms = {0};

static void showUpSlopesWalkFSMs()
{
    showFSM(&g_upslopes_walk_fsms);
}

void initialUpSlopesWalkState(void)
{
    initializeFSM(&g_upslopes_walk_fsms, "UpSlopesWalkFSMs");
    g_upslopes_walk_state.showFSMs = showUpSlopesWalkFSMs;
}

void intoUpSlopesWalkState(void)
{
}

void exitUpSlopesWalkState(void)
{
}

unsigned int checkConditonOfUpSlopesWalkState(void)
{
        return 0;
}

void runUpSlopesWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running upslopes walk fsms...\n");
    #endif
}
