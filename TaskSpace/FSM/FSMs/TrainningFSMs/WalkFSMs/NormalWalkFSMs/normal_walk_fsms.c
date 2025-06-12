#include "FSM_config.h"
#include "FSM.h"
#include "normal_walk_fsms.h"

FSMState g_normal_walk_state = {0};
FSM g_normal_walk_fsms = {0};

static void showNormalWalkFSMs()
{
    showFSM(&g_normal_walk_fsms);
}

void initialNormalWalkState(void)
{
    initializeFSM(&g_normal_walk_fsms, "NormalWalkFSMs");
    g_normal_walk_state.showFSMs = showNormalWalkFSMs;
}

void intoNormalWalkState(void)
{
}

void exitNormalWalkState(void)
{
}

unsigned int checkConditonOfNormalWalkState(void)
{
        return 0;
}

void runNormalWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running normal walk fsms...\n");
    #endif
}
