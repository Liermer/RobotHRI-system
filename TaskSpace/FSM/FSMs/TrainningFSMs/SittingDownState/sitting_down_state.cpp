#include "FSM_config.hpp"
#include "FSM.hpp"
#include "trainning_fsms.hpp"

FSMState g_sitting_down_state = {0};

void initialSittingDownState(void)
{
}

void intoSittingDownState(void)
{
}

void exitSittingDownState(void)
{
}

unsigned int checkConditonOfSittingDownState(void)
{
        return TRAINNING_FSM_ID_SEATED;
}

void runSittingDownState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running sitting down state...\n");
    #endif
}
