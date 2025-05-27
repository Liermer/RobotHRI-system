#include "FSM_config.h"
#include "FSM.h"
#include "standing_fsms.h"

FSMState g_single_leg_step_state = {0};
FSM g_single_leg_step_fsms = {0};

static void showSingleLegStepFSMs()
{
    showFSM(&g_single_leg_step_fsms);
}

void initialSingleLegStepState(void)
{
    initializeFSM(&g_single_leg_step_fsms, "SingleLegStepFSMs");
    g_single_leg_step_state.showFSMs = showSingleLegStepFSMs;
}

void intoSingleLegStepState(void)
{
}

void exitSingleLegStepState(void)
{
}

unsigned int checkConditonOfSingleLegStepState(void)
{
        return 0;
}

void runSingleLegStepState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running single leg step fsms...\n");
    #endif
}
