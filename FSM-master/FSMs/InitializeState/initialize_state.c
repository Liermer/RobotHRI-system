/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file initialize_state.c
 * @brief      initialize state in top FSMs, in this state, we should initialize all 
 *                   hardwares and parameters of system
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.11, 2017
 * @version    Rehab v1.0.0.0
 */
#include "FSM_config.h"
#include "FSM.h"
#include "top_fsms.h"

FSMState g_initialize_state = {0};

void initialInitializeState(void)
{
}

void intoInitializeState(void)
{
}

void exitInitializeState(void)
{
}

unsigned int checkConditonOfInitializeState(void)
{
    return TOP_FSM_ID_SYSTEM_CHECK;
}

void runInitializeState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running initialize state...\n");
    #endif
}
