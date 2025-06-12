#include "FSM_config.h"
#include "FSM.h"
#include "downslopes_walk_fsms.h"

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
        return 0;
}

void runDownSlopesWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running downslopes walk fsms...\n");
    #endif
}
