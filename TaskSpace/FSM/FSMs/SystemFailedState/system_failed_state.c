#include "FSM_config.h"
#include "FSM.h"

FSMState g_system_failed_state = {0};

void initialSystemFailedState(void)
{
}

void intoSystemFailedState(void)
{
}

void exitSystemFailedState(void)
{
}

unsigned int checkConditonOfSystemFailedState(void)
{
    return 0;
}

void runSystemFailedState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running system failed state...\n");
    #endif
}
