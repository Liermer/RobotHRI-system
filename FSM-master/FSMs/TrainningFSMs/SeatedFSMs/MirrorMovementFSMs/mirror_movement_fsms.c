#include "FSM_config.h"
#include "FSM.h"
#include "mirror_movement_fsms.h"

FSMState g_mirror_movement_state = {0};
FSM g_mirror_movement_fsms = {0};

static void showMirrorMovemmentFSMs()
{
    showFSM(&g_mirror_movement_fsms);
}

void initialMirrorMovemmentState(void)
{
    initializeFSM(&g_mirror_movement_fsms, "MirrorMovemmentFSMs");
    g_mirror_movement_state.showFSMs = showMirrorMovemmentFSMs;
}

void intoMirrorMovemmentState(void)
{
}

void exitMirrorMovemmentState(void)
{
}

unsigned int checkConditonOfMirrorMovemmentState(void)
{
        return 0;
}

void runMirrorMovemmentState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running mirror movement fsms...\n");
    #endif
}
