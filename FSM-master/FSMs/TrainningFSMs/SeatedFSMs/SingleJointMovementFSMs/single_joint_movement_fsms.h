#ifndef __SINGLE_JOINT_MOVEMENT_FSMS_H__
#define __SINGLE_JOINT_MOVEMENT_FSMS_H__

typedef enum
{
    SINGLE_JOINT_MOVEMENT_FSM_ID_NONE=0, // kept by default
}SingleJointMovementFSMID;

extern FSMState g_single_joint_movement_state;

void initialSingleJointMovementState(void);
void intoSingleJointMovementState(void);
void exitSingleJointMovementState(void);
unsigned int checkConditonOfSingleJointMovementState(void);
void runSingleJointMovementState(void);

#endif
