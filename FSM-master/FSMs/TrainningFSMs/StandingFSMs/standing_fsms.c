#include "FSM_config.h"
#include "FSM.h"
#include "single_leg_raise_fsms.h"
#include "single_leg_step_fsms.h"
#include "trainning_fsms.h"
#include "standing_fsms.h"

FSMState g_standing_state = {0};
FSM g_standing_fsms = {0};

static void showStandingFSMs()
{
    showFSM(&g_standing_fsms);
}

void initialStandingState(void)
{
    initializeFSMState(&g_single_leg_raise_state, "SingleLegRaiseState", STANDING_FSM_ID_SINGLE_LEG_RAISE, MULT_STATES, initialSingleLegRaiseState, intoSingleLegRaiseState, exitSingleLegRaiseState, checkConditonOfSingleLegRaiseState, runSingleLegRaiseState);
    initializeFSMState(&g_single_leg_step_state, "SingleLegStepState", STANDING_FSM_ID_SINGLE_LEG_STEP, MULT_STATES, initialSingleLegStepState, intoSingleLegStepState, exitSingleLegStepState, checkConditonOfSingleLegStepState, runSingleLegStepState);

    initializeFSM(&g_standing_fsms, "StandingFSMs");

    addStateToFSM(&g_standing_fsms, &g_single_leg_raise_state);
    addStateToFSM(&g_standing_fsms, &g_single_leg_step_state);

    //initialze all the sub states
    initialStatesInFSM(&g_standing_fsms);

    g_standing_fsms.current_state = &g_standing_state;
    g_standing_state.showFSMs = showStandingFSMs;
}

void intoStandingState(void)
{
    printf("into standing  state\n");
}

void exitStandingState(void)
{
    printf("exit standing  state\n");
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
