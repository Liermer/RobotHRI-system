/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file FSM.h
 * @brief      This is the header file of FSM
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __FSM_H__
#define __FSM_H__

#include "FSM_state.h"

typedef struct
{
    char name[32];
    FSMState *current_state;
    FSMState *state_queue_head;

    void (*initializeFSM)(void);
    void (*exitFSM)(void);
    void (*runFSM)(void);
}FSM;

void initializeFSM(FSM *fsm, const char name[32]);
int addStateToFSM(FSM *fsm, FSMState *state);
int removeStateFromFSM(FSM *fsm, const unsigned int id);
void runFSM(FSM *fsm);
void initialStatesInFSM(FSM *fsm);
void showFSM(FSM *fsm);
FSMState* findStateByID(FSM* fsm, const unsigned int id);
FSMState* findStateByName(FSM* fsm, const char *name);

#endif
