#include "FSM_config.h"
#include "FSM.h"
#include "top_fsms.h"

FSMState g_system_check_state = {0};

void initialSystemCheckState(void)
{
}

void intoSystemCheckState(void)
{
}

void exitSystemCheckState(void)
{
}

unsigned int checkConditonOfSystemCheckState(void)
{
    // return TOP_FSM_ID_DEVICE_LOST;
    return TOP_FSM_ID_SYSTEM_READY;
}

void runSystemCheckState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running system check state...\n");
    #endif
}
