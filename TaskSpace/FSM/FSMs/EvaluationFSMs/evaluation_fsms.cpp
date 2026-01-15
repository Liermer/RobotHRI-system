#include "FSM_config.hpp"
#include "FSM.hpp"
#include "evaluation_fsms.hpp"

FSMState g_evaluation_state = {0};
FSM g_evaluation_fsms = {0};

static void showEvaluationFSMs(void)
{
    showFSM(&g_evaluation_fsms);
}

void initializeEvaluationFSMs(void)
{
    initializeFSM(&g_evaluation_fsms, "EvaluationFSMs");

    // initialize all the states in FSMs
    initialStatesInFSM(&g_evaluation_fsms);

    // initialize current_state
    g_evaluation_state.showFSMs = showEvaluationFSMs;
}

void initialEvaluationState(void)
{
    initializeEvaluationFSMs();
}

void intoEvaluationState(void)
{
}

void exitEvaluationState(void)
{
}

unsigned int checkConditonOfEvaluationState(void)
{
    return 0;
}

void runEvaluationState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running evaluation fsms...\n");
    #endif
    runFSM(&g_evaluation_fsms);
}
