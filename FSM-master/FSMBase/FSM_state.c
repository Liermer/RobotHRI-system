/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file FSM_state.c
 * @brief      This is the FSM kernel file
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#include "FSM_config.h"
#include "string.h"
#include "FSM_state.h"

 /**
  * @brief      initialize the fsm state
  *
  * @param      fsm_state  The fsm state
  * @param      name32     The name 32
  * @param      id         The identifier
  *
  * @return     none
  */

void initializeFSMState(FSMState *fsm_state, 
                                        const char name[32], 
                                        const int id,
                                        const StateType state_type,
                                        void (*initialState)(void),
                                        void (*intoState)(void),
                                        void (*exitState)(void),
                                        unsigned int (*checkCondition)(void),
                                        void (*runState)(void))
{
    if(NULL == fsm_state)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("initialize %s error, the fsm_state can not be NULL\n", name);
        #endif
        return;
    }

    strcpy(fsm_state->name, name);
    fsm_state->id = id;
    fsm_state->state_type = state_type;
    fsm_state->state_status = STATE_INITIALIZED;
    fsm_state->next_state = NULL;

    fsm_state->initialState = initialState;
    fsm_state->intoState = intoState;
    fsm_state->exitState = exitState;
    fsm_state->checkCondition = checkCondition;
    fsm_state->runState = runState;
}

void showState(FSMState *state)
{
    if(NULL == state)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("show fsm state error, the state can not be NULL\n");
        #endif
        return;
    }

    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("state name: %s,  id: %d, type: %d, status: %d\n", state->name, state->id, state->state_type, state->state_status);
    #endif
}
