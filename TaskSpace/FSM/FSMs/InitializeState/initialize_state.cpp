#include "FSM_config.hpp"
#include "FSM.hpp"
#include "top_fsms.hpp"

FSMState g_initialize_state = {0};

void initialInitializeState(void)
{
}

void intoInitializeState(void)
{
}

void exitInitializeState(void)
{
}

unsigned int checkConditonOfInitializeState(void)
{
    return TOP_FSM_ID_SYSTEM_CHECK;
}

void runInitializeState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running initialize state...\n");
    #endif
}
