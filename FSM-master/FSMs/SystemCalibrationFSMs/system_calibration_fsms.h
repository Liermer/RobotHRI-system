/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file system_calibration_fsms.h
 * @brief      This is the header file of system_calibration_fsms.c
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.11, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __SYSTEM_CALIBRATION_FSMS_H__
#define __SYSTEM_CALIBRATION_FSMS_H__

typedef enum
{
    SYSTEM_CALIBRATION_FSM_ID_NONE = 0, // kept by default
    SYSTEM_CALIBRATION_FSM_ID_SEATED,
    SYSTEM_CALIBRATION_FSM_ID_STANDING_UP,
    SYSTEM_CALIBRATION_FSM_ID_SITTING_DOWN,
    SYSTEM_CALIBRATION_FSM_ID_STANDING,
    SYSTEM_CALIBRATION_FSM_ID_WALK
}SystemCalibrationFSMID;

extern FSMState g_system_calibration_state;

void initialSystemCalibrationState(void);
void intoSystemCalibrationState(void);
void exitSystemCalibrationState(void);
unsigned int checkConditonOfSystemCalibrationState(void);
void runSystemCalibrationState(void);

#endif
