/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file top_fsms.h
 * @brief      This is the header file of top_fsms.c
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __TOP_FSMS_H__
#define __TOP_FSMS_H__

typedef enum
{
    TOP_FSM_ID_NONE = 0, // kept by default
    TOP_FSM_ID_INITIALIZE,
    TOP_FSM_ID_SYSTEM_CHECK,
    TOP_FSM_ID_SYSTEM_READY,
    TOP_FSM_ID_DEVICE_LOST,
    TOP_FSM_ID_SYSTEM_FAILED,
    TOP_FSM_ID_TRAINNING,
    TOP_FSM_ID_EVALUATION,
    TOP_FSM_ID_SYSTEM_CALIBRATION
}TopFSMID;

void initializeTopFSMs(void);

#endif
