#include "FSM_config.h"
#include "FSM.h"
#include "double_stance_fsms.h"

FSMState g_double_stance_state = {0};
FSM g_double_stance_fsms = {0};

static void showDoubleStanceFSMs()
{
    showFSM(&g_double_stance_fsms);
}

void initialDoubleStanceState(void)
{
    initializeFSM(&g_double_stance_fsms, "DoubleStanceFSMs");
    g_double_stance_state.showFSMs = showDoubleStanceFSMs;
}

void intoDoubleStanceState(void)
{
}

void exitDoubleStanceState(void)
{
}

unsigned int checkConditonOfDoubleStanceState(void)
{
        return 0;
}

void runDoubleStanceState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running double stance fsms...\n");
    #endif
}
