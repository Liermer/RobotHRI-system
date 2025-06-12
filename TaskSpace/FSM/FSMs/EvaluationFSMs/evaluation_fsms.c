/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file evaluation_fsms.c
 * @brief      This is the top state of evaluation FSMs
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.11, 2017
 * @version    Rehab v1.0.0.0
 */
#include "FSM_config.h"
#include "FSM.h"
#include "evaluation_fsms.h"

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
