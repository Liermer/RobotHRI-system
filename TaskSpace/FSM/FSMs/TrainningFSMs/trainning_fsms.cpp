#include "FSM_config.hpp"
#include "FSM.hpp"
#include "seated_fsms.hpp"
#include "standing_up_state.hpp"
#include "sitting_down_state.hpp"
#include "standing_fsms.hpp"
#include "walk_fsms.hpp"
#include "top_fsms.hpp"
#include "trainning_fsms.hpp"

FSMState g_trainning_state = {0};
FSM g_trainning_fsms = {0};

static void showTrainningFSMs(void)
{
    showFSM(&g_trainning_fsms);
}

void initializeTrainningFSMs(void)
{
    initializeFSMState(&g_seated_state, "SeatedState", TRAINNING_FSM_ID_SEATED, MULT_STATES, initialSeatedState, intoSeatedState, exitSeatedState, checkConditonOfSeatedState, runSeatedState);
    initializeFSMState(&g_standing_up_state, "StandingUpState", TRAINNING_FSM_ID_STANDING_UP, SINGLE_STATE, initialStandingUpState, intoStandingUpState, exitStandingUpState, checkConditonOfStandingUpState, runStandingUpState);
    initializeFSMState(&g_sitting_down_state, "SittingDownState", TRAINNING_FSM_ID_SITTING_DOWN, SINGLE_STATE, initialSittingDownState, intoSittingDownState, exitSittingDownState, checkConditonOfSittingDownState, runSittingDownState);
    initializeFSMState(&g_standing_state, "StandingState", TRAINNING_FSM_ID_STANDING, SINGLE_STATE, initialStandingState, intoStandingState, exitStandingState, checkConditonOfStandingState, runStandingState);
    initializeFSMState(&g_walk_state, "WalkState", TRAINNING_FSM_ID_WALK, MULT_STATES, initialWalkState, intoWalkState, exitWalkState, checkConditonOfWalkState, runWalkState);

    initializeFSM(&g_trainning_fsms, "TrainningFSMs");

    addStateToFSM(&g_trainning_fsms, &g_seated_state);
    addStateToFSM(&g_trainning_fsms, &g_standing_up_state);
    addStateToFSM(&g_trainning_fsms, &g_sitting_down_state);
    addStateToFSM(&g_trainning_fsms, &g_standing_state);
    addStateToFSM(&g_trainning_fsms, &g_walk_state);

    // initialize all the states in FSMs
    initialStatesInFSM(&g_trainning_fsms);

    // initialize current_state
    g_trainning_fsms.current_state = &g_seated_state;
    g_trainning_state.showFSMs = showTrainningFSMs;
    g_trainning_state.state_status = STATE_INITIALIZED;
}

void initialTrainningState(void)
{
    initializeTrainningFSMs();
}

void intoTrainningState(void)
{
    g_current_fsm_state = G_STATE_TOP_TRAINING;
}

void exitTrainningState(void)
{
}

unsigned int checkConditonOfTrainningState(void)
{
    return 0;
}

void runTrainningState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running trainning fsms...\n");
    #endif
    runFSM(&g_trainning_fsms);
}
