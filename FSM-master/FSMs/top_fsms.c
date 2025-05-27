/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file top_fsms.c
 * @brief      This is the Top FSMs source file, including the top FSMs's states 
 *                   initialization and top FSM's initialization.
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#include "FSM_config.h"
#include "FSM.h"
#include "initialize_state.h"
#include "system_check_state.h"
#include "system_ready_state.h"
#include "system_failed_state.h"
#include "device_lost_state.h"
#include "trainning_fsms.h"
#include "evaluation_fsms.h"
#include "system_calibration_fsms.h"
#include "top_fsms.h"

FSM g_top_fsms = {0};

void initializeTopFSMs(void)
{
    initializeFSMState(&g_initialize_state, "InitializeState", TOP_FSM_ID_INITIALIZE, SINGLE_STATE, initialInitializeState, intoInitializeState, exitInitializeState, checkConditonOfInitializeState, runInitializeState);
    initializeFSMState(&g_system_check_state, "SystemCheckState", TOP_FSM_ID_SYSTEM_CHECK, SINGLE_STATE, initialSystemCheckState, intoSystemCheckState, exitSystemCheckState, checkConditonOfSystemCheckState, runSystemCheckState);
    initializeFSMState(&g_system_ready_state, "SystemReadyState", TOP_FSM_ID_SYSTEM_READY, SINGLE_STATE, initialSystemReadyState, intoSystemReadyState, exitSystemReadyState, checkConditonOfSystemReadyState, runSystemReadyState);
    initializeFSMState(&g_device_lost_state, "DeviceLostState", TOP_FSM_ID_DEVICE_LOST, SINGLE_STATE, initialDeviceLostState, intoDeviceLostState, exitDeviceLostState, checkConditonOfDeviceLostState, runDeviceLostState);
    initializeFSMState(&g_system_failed_state, "SystemFailedState", TOP_FSM_ID_SYSTEM_FAILED, SINGLE_STATE, initialSystemFailedState, intoSystemFailedState, exitSystemFailedState, checkConditonOfSystemFailedState, runSystemFailedState);
    initializeFSMState(&g_trainning_state, "TrainningState", TOP_FSM_ID_TRAINNING, MULT_STATES, initialTrainningState, intoTrainningState, exitTrainningState, checkConditonOfTrainningState, runTrainningState);
    initializeFSMState(&g_evaluation_state, "EvaluationState", TOP_FSM_ID_EVALUATION, MULT_STATES, initialEvaluationState, intoEvaluationState, exitEvaluationState, checkConditonOfEvaluationState, runEvaluationState);
    initializeFSMState(&g_system_calibration_state, "SystemCalibrationState", TOP_FSM_ID_SYSTEM_CALIBRATION, MULT_STATES, initialSystemCalibrationState, intoSystemCalibrationState, exitSystemCalibrationState, checkConditonOfSystemCalibrationState, runSystemCalibrationState);

    initializeFSM(&g_top_fsms, "TopFSMs");

    addStateToFSM(&g_top_fsms, &g_initialize_state);
    addStateToFSM(&g_top_fsms, &g_system_check_state);
    addStateToFSM(&g_top_fsms, &g_system_ready_state);
    addStateToFSM(&g_top_fsms, &g_device_lost_state);
    addStateToFSM(&g_top_fsms, &g_system_failed_state);
    addStateToFSM(&g_top_fsms, &g_trainning_state);
    addStateToFSM(&g_top_fsms, &g_evaluation_state);
    addStateToFSM(&g_top_fsms, &g_system_calibration_state);

    // Initialize all states and the specific initialization of states in FSMs
    initialStatesInFSM(&g_top_fsms);

    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("\n===Initialize all FSMs finished\n");
    #endif

    //initialize the current_state
    g_top_fsms.current_state = &g_initialize_state;
}
