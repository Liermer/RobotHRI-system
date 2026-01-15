#include "FSM_config.hpp"
#include "FSM.hpp"
#include "top_fsms.hpp"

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
