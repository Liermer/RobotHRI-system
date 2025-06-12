#include "FSM_config.h"
#include "FSM.h"
#include "top_fsms.h"

FSMState g_system_ready_state = {0};

void initialSystemReadyState(void)
{
}

void intoSystemReadyState(void)
{
}

void exitSystemReadyState(void)
{
}

unsigned int checkConditonOfSystemReadyState(void)
{
    return TOP_FSM_ID_TRAINNING;
}

void runSystemReadyState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running system ready state...\n");
    #endif
}
