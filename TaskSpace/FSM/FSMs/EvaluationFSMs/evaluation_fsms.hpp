/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file evaluation_fsms.h
 * @brief      This is the header file of evaluation_fsms.c
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.11, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __EVALUATION_FSMS_H__
#define __EVALUATION_FSMS_H__

typedef enum
{
    EVALUATION_FSM_ID_NONE = 0, // kept by default
    EVALUATION_FSM_ID_SEATED,
    EVALUATION_FSM_ID_STANDING_UP,
    EVALUATION_FSM_ID_SITTING_DOWN,
    EVALUATION_FSM_ID_STANDING,
    EVALUATION_FSM_ID_WALK
}EvaluationFSMID;

extern FSMState g_evaluation_state;

void initialEvaluationState(void);
void intoEvaluationState(void);
void exitEvaluationState(void);
unsigned int checkConditonOfEvaluationState(void);
void runEvaluationState(void);

#endif
