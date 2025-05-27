#include "FSM_config.h"
#include "FSM.h"
#include "top_fsms.h"

FSMState g_device_lost_state = {0};

void initialDeviceLostState(void)
{
}

void intoDeviceLostState(void)
{
}

void exitDeviceLostState(void)
{
}

unsigned int checkConditonOfDeviceLostState(void)
{
    return TOP_FSM_ID_SYSTEM_CHECK;
}

void runDeviceLostState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running device lost state...\n");
    #endif
}
