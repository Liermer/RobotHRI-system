#include "FSM_config.h"
#include "FSM.h"
#include "mirror_walk_fsms.h"

FSMState g_mirror_walk_state = {0};
FSM g_mirror_walk_fsms = {0};

static void showMirrorWalkFSMs()
{
    showFSM(&g_mirror_walk_fsms);
}

void initialMirrorWalkState(void)
{
    initializeFSM(&g_mirror_walk_fsms, "MirrorWalkFSMs");
    g_mirror_walk_state.showFSMs = showMirrorWalkFSMs;
}

void intoMirrorWalkState(void)
{
}

void exitMirrorWalkState(void)
{
}

unsigned int checkConditonOfMirrorWalkState(void)
{
        return 0;
}

void runMirrorWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running mirror walk fsms...\n");
    #endif
}
