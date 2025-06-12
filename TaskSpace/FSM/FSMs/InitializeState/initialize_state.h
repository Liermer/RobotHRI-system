/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file initialize_state.h
 * @brief      This is the header file of initialize_state.c
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.11, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __INITIALIZE_STATE_H__
#define __INITIALIZE_STATE_H__

extern FSMState g_initialize_state;

void initialInitializeState(void);
void intoInitializeState(void);
void exitInitializeState(void);
unsigned int checkConditonOfInitializeState(void);
void runInitializeState(void);

#endif
