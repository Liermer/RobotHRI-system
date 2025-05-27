#include "FSM_config.h"
#include "FSM.h"
#include "single_joint_movement_fsms.h"

FSMState g_single_joint_movement_state = {0};
FSM g_single_joint_movement_fsms = {0};

static void showSingleJointMovementFSMs()
{
    showFSM(&g_single_joint_movement_fsms);
}

void initialSingleJointMovementState(void)
{
    initializeFSM(&g_single_joint_movement_fsms, "SingleJointMovementFSMs");
    g_single_joint_movement_state.showFSMs = showSingleJointMovementFSMs;
}

void intoSingleJointMovementState(void)
{
}

void exitSingleJointMovementState(void)
{
}

unsigned int checkConditonOfSingleJointMovementState(void)
{
        return 0;
}

void runSingleJointMovementState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running single joint movement fsms...\n");
    #endif
}
