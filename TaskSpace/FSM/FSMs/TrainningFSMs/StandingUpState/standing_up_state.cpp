#include "FSM_config.hpp"
#include "FSM.hpp"
#include "trainning_fsms.hpp"

FSMState g_standing_up_state = {0};

void initialStandingUpState(void)
{
}

void intoStandingUpState(void)
{
}

void exitStandingUpState(void)
{
}

unsigned int checkConditonOfStandingUpState(void)
{
        return TRAINNING_FSM_ID_STANDING;
}

void runStandingUpState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running standing up state...\n");
    #endif
}
