/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file trainning_fsms.h
 * @brief      This is the header file of trainning_fsms.c
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __TRAINNING_FSMS_H__
#define __TRAINNING_FSMS_H__

typedef enum
{
    TRAINNING_FSM_ID_NONE = 0, // kept by default
    TRAINNING_FSM_ID_SEATED,
    TRAINNING_FSM_ID_STANDING_UP,
    TRAINNING_FSM_ID_SITTING_DOWN,
    TRAINNING_FSM_ID_STANDING,
    TRAINNING_FSM_ID_WALK
}TrainningFSMID;

extern FSMState g_trainning_state;

void initialTrainningState(void);
void intoTrainningState(void);
void exitTrainningState(void);
unsigned int checkConditonOfTrainningState(void);
void runTrainningState(void);

#endif
