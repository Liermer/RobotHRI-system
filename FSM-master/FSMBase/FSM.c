/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file FSM.c
 * @brief      This is the FSM kernel file
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#include "FSM_config.h"
#include "string.h"
#include "FSM.h"

/**
 * @brief      initialize the FSM
 *
 * @param      fsm     The fsm
 * @param      name32  The name 32
 *
 * @return     none
 */
void initializeFSM(FSM *fsm, const char name[32])
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("initialize %s error, the fsm can not be NULL\n", name);
        #endif
        return;
    }

    strcpy(fsm->name, name);
    fsm->current_state = NULL;
    fsm->state_queue_head = NULL;
}

/**
 * @brief      adds a state to fsm.
 *
 * @param      fsm    The fsm
 * @param      state  The state
 *
 * @return     TRUE: added successfully, FALSE:added failed
 */
int addStateToFSM(FSM *fsm, FSMState *state)
{
    if(NULL == state)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Add state error, the state can not be NULL\n");
        #endif
        return FALSE;
    }

    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Add %s into fsm error, the fsm can not be NULL\n", state->name);
        #endif
        return FALSE;
    }

    FSMState *head = fsm->state_queue_head;

    if(NULL == head)
    {
        fsm->state_queue_head = state;
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("\nAdd %s into %s's head\n", state->name, fsm->name);
        #endif
        return TRUE;
    }
    else
    {
        if(head->id == state->id) ///< check if the new state has the same ID with head
        {
            #ifdef FSM_STD_IN_OUT_ENABLE
            printf("Error: add %s to %s failed, the %s has the same ID with %s\n", state->name, fsm->name, state->name, head->name);
            #endif
            return FALSE;
        }

        FSMState *next_state = head->next_state;
        while(next_state != NULL)
        {
            head = head->next_state;
            next_state = head->next_state;

            if(head->id == state->id) ///< check if the new state has the same ID with state in queue
            {
                #ifdef FSM_STD_IN_OUT_ENABLE
                printf("Error: add %s to %s failed, the %s has the same ID with %s\n", state->name, fsm->name, state->name, head->name);
                #endif
                return FALSE;
            }
        }

        state->next_state = NULL;
        head->next_state = state;

        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Add %s into %s\n", state->name, fsm->name);
        #endif

        return TRUE;
    }
}

/**
 * @brief      Removes a state from fsm.
 *
 * @param      fsm   The fsm
 * @param      id    The identifier
 *
 * @return     TRUE: remove successfully, FALSE:remove failed
 */
int removeStateFromFSM(FSM *fsm, const unsigned int id)
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Remove state from fsm error, the fsm can not be NULL\n");
        #endif
        return FALSE;
    }

    FSMState *head = fsm->state_queue_head;
    FSMState *tmp_state = head;

    if(NULL == head)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Remove state from %s error, the %s has no state in it's state queue\n", fsm->name, fsm->name);
        #endif
        return TRUE;
    }
    else if(head->id == id)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Remove %s from %s \n", head->name, fsm->name);
        #endif
        fsm->state_queue_head  = fsm->state_queue_head->next_state;

        return TRUE;
    }
    else
    {
        tmp_state = head;
        head = head->next_state;
        while(head != NULL)
        {
            if(head->id == id)
            {
                tmp_state->next_state = head->next_state;

                #ifdef FSM_STD_IN_OUT_ENABLE
                printf("Remove %s from %s \n", head->name, fsm->name);
                #endif
                return TRUE;
            }

            tmp_state = head;
            head = head->next_state;
        }

        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Remove state from %s error,  %s has no such state\n", fsm->name, fsm->name);
        #endif
        return FALSE;
    }
}

/**
 * @brief      find a state in FSM by state ID
 *
 * @param      fsm   The fsm
 * @param      id    The identifier
 *
 * @return     the pointer to the state or NULL
 */
FSMState* findStateByID(FSM* fsm, const unsigned int id)
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Find state error, the fsm can not be NULL\n");
        #endif
        return NULL;
    }

    FSMState *state = fsm->state_queue_head;
    while(state != NULL)
    {
        if(state->id == id)
        {
            return state;
        }

        state = state->next_state;
    }

    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("Find state in %s error, %s has no such state\n", fsm->name, fsm->name);
    #endif
    return NULL;
}

/**
 * @brief      find a state in FSM by state name
 *
 * @param      fsm   The fsm
 * @param      id    The identifier
 *
 * @return     the pointer to the state or NULL
 */
FSMState* findStateByName(FSM* fsm, const char *name)
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Find state error, the fsm can not be NULL\n");
        #endif
        return NULL;
    }

    if(NULL == name)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Find state error, the name can not be NULL\n");
        #endif
        return NULL;
    }

    FSMState *state = fsm->state_queue_head;
    while(state != NULL)
    {
        if(strcmp(state->name, name) == 0)
        {
            return state;
        }

        state = state->next_state;
    }

    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("Find state in %s error, %s has no such state\n", fsm->name, fsm->name);
    #endif
    return NULL;
}

/**
 * @brief      run FSM
 *
 * @param      fsm   The fsm
 *
 * @return     none
 */
void runFSM(FSM *fsm)
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("Remove state from fsm error, the fsm can not be NULL\n");
        #endif
        return;
    }

    FSMState *current_state = fsm->current_state;
    current_state->runState();
    
    unsigned int state_id = current_state->checkCondition();

    // transfer the current state to another
    if(state_id != 0)
    {
        current_state->state_status = STATE_END;
        current_state->exitState();
        fsm->current_state = findStateByID(fsm, state_id);
        current_state = fsm->current_state;
        current_state->intoState();
        current_state->state_status = STATE_RUNNING;
    }
}

void initialStatesInFSM(FSM *fsm)
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("show fsm error, the fsm can not be NULL\n");
        #endif
        return;
    }

    FSMState *current_state = fsm->state_queue_head;
    while(current_state != NULL)
    {
        current_state->initialState();
        current_state = current_state->next_state;
    }
}

/**
 * @brief      Shows the fsm.
 *
 * @param      fsm   The fsm
 *
 * @return     { description_of_the_return_value }
 */
void showFSM(FSM *fsm)
{
    if(NULL == fsm)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("show fsm error, the fsm can not be NULL\n");
        #endif
        return;
    }

    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("\nFSM name:%s\n", fsm->name);
    #endif

    FSMState *current_state = fsm->state_queue_head;
    if(NULL == current_state)
    {
        #ifdef FSM_STD_IN_OUT_ENABLE
        printf("%s has no state\n", fsm->name);
        #endif
        return;
    }
    else
    {
        while(current_state != NULL)
        {
            showState(current_state);
            if(MULT_STATES == current_state->state_type)
            {
                current_state->showFSMs();
            }
            current_state = current_state->next_state;
        }
    }
}
