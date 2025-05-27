#ifndef __SINGLE_LEG_MOVEMENT_FSMS_H__
#define __SINGLE_LEG_MOVEMENT_FSMS_H__

typedef enum
{
    SINGLE_LEG_MOVEMENT_FSM_ID_NONE=0, // kept by default
}SingleLegMovementFSMID;

extern FSMState g_single_leg_movement_state;

void initialSingleLegMovementState(void);
void intoSingleLegMovementState(void);
void exitSingleLegMovementState(void);
unsigned int checkConditonOfSingleLegMovementState(void);
void runSingleLegMovementState(void);

#endif
