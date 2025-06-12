#include "FSM_config.h"
#include "FSM.h"
#include "seated_keep_fsms.h"
#include "trainning_fsms.h"
#include "seated_fsms.h"

FSMState g_seated_state = {0};
FSM g_seated_fsms = {0};

static void showSeatedFSMs()
{
    showFSM(&g_seated_fsms);
}

void initialSeatedState(void)
{
    initializeFSMState(&g_seated_keep_state, "SeatedKeepState", SEATED_FSM_ID_SINGLE_JOINT_MOVEMENT, MULT_STATES, initialSeatedKeepState, intoSeatedKeepState, exitSeatedKeepState, checkConditonOfSeatedKeepState, runSeatedKeepState);

    initializeFSM(&g_seated_fsms, "SeatedFSMs");

    addStateToFSM(&g_seated_fsms, &g_seated_keep_state);

    //initialze all the sub states
    initialStatesInFSM(&g_seated_fsms);

    g_seated_fsms.current_state = &g_seated_state;
    g_seated_state.showFSMs = showSeatedFSMs;
}

void intoSeatedState(void)
{
}

void exitSeatedState(void)
{
}

unsigned int checkConditonOfSeatedState(void)
{
        return TRAINNING_FSM_ID_STANDING_UP;
}

void runSeatedState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running seated fsms...\n");
    #endif
}
