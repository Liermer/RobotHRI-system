#include "FSM_config.h"
#include "FSM.h"
#include "trainning_fsms.h"
#include "standing_fsms.h"

FSMState g_standing_state = {0};
FSM g_standing_fsms = {0};

static void showStandingFSMs()
{
    // showFSM(&g_standing_fsms);
}

void initialStandingState(void)
{
}

void intoStandingState(void)
{
}

void exitStandingState(void)
{
}

unsigned int checkConditonOfStandingState(void)
{
        return TRAINNING_FSM_ID_WALK;
}

void runStandingState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running standing fsms...\n");
    #endif
}
