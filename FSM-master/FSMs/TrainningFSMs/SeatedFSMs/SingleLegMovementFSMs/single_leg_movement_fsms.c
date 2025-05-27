#include "FSM_config.h"
#include "FSM.h"
#include "single_leg_movement_fsms.h"

FSMState g_single_leg_movement_state = {0};
FSM g_single_leg_movement_fsms = {0};

static void showSingleLegMovementFSMs()
{
    showFSM(&g_single_leg_movement_fsms);
}

void initialSingleLegMovementState(void)
{
    initializeFSM(&g_single_leg_movement_fsms, "SingleLegMovementFSMs");
    g_single_leg_movement_state.showFSMs = showSingleLegMovementFSMs;
}

void intoSingleLegMovementState(void)
{
}

void exitSingleLegMovementState(void)
{
}

unsigned int checkConditonOfSingleLegMovementState(void)
{
        return 0;
}

void runSingleLegMovementState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running single leg movement fsms...\n");
    #endif
}
