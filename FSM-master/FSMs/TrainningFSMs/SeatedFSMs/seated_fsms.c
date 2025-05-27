#include "FSM_config.h"
#include "FSM.h"
#include "single_joint_movement_fsms.h"
#include "single_leg_movement_fsms.h"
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
    initializeFSMState(&g_single_joint_movement_state, "SingleJointMovementState", SEATED_FSM_ID_SINGLE_JOINT_MOVEMENT, MULT_STATES, initialSingleJointMovementState, intoSingleJointMovementState, exitSingleJointMovementState, checkConditonOfSingleJointMovementState, runSingleJointMovementState);
    initializeFSMState(&g_single_leg_movement_state, "SingleLegMovementState", SEATED_FSM_ID_SINGLE_LEG_MOVEMENT, MULT_STATES, initialSingleLegMovementState, intoSingleLegMovementState, exitSingleLegMovementState, checkConditonOfSingleLegMovementState, runSingleLegMovementState);

    initializeFSM(&g_seated_fsms, "SeatedFSMs");

    addStateToFSM(&g_seated_fsms, &g_single_joint_movement_state);
    addStateToFSM(&g_seated_fsms, &g_single_leg_movement_state);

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
