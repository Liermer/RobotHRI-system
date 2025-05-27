#include "FSM_config.h"
#include "FSM.h"
#include "standing_fsms.h"

FSMState g_single_leg_raise_state = {0};
FSM g_single_leg_raise_fsms = {0};

static void showSingleLegRaiseFSMs()
{
    showFSM(&g_single_leg_raise_fsms);
}

void initialSingleLegRaiseState(void)
{
    initializeFSM(&g_single_leg_raise_fsms, "SingleLegRaiseFSMs");
    g_single_leg_raise_state.showFSMs = showSingleLegRaiseFSMs;
}

void intoSingleLegRaiseState(void)
{
}

void exitSingleLegRaiseState(void)
{
}

unsigned int checkConditonOfSingleLegRaiseState(void)
{
        return 0;
}

void runSingleLegRaiseState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running single leg raise fsms...\n");
    #endif
}
