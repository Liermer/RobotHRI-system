#include "FSM_config.hpp"
#include "FSM.hpp"
#include "system_calibration_fsms.hpp"

FSMState g_system_calibration_state = {0};
FSM g_system_calibration_fsms = {0};

static void showSystemCalibrationFSMs(void)
{
    showFSM(&g_system_calibration_fsms);
}

void initializeSystemCalibrationFSMs(void)
{
    // initializeFSMState(&g_seated_state, "SeatedState", TRAINNING_FSM_ID_SEATED, MULT_STATES, initialSeatedState, intoSeatedState, exitSeatedState, checkConditonOfSeatedState, runSeatedState);

    initializeFSM(&g_system_calibration_fsms, "SystemCalibrationFSMs");

    // addStateToFSM(&g_system_calibration_fsms, &g_seated_state);

    // initialize all the states in FSMs
    initialStatesInFSM(&g_system_calibration_fsms);

    // initialize current_state
    // g_system_calibration_fsms..current_state = &g_seated_state;
    g_system_calibration_state.showFSMs = showSystemCalibrationFSMs;
}

void initialSystemCalibrationState(void)
{
    initializeSystemCalibrationFSMs();
}

void intoSystemCalibrationState(void)
{
}

void exitSystemCalibrationState(void)
{
}

unsigned int checkConditonOfSystemCalibrationState(void)
{
    return 0;
}

void runSystemCalibrationState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running system calibration fsms...\n");
    #endif
    runFSM(&g_system_calibration_fsms);
}
