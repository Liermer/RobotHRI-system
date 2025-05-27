#ifndef __MIRROR_MOVEMENT_FSMS_H__
#define __MIRROR_MOVEMENT_FSMS_H__

typedef enum
{
    MIRROR_MOVEMENT_FSM_ID_NONE=0, // kept by default
}MirrorMovementFSMID;

extern FSMState g_mirror_movement_state;

void initialMirrorMovementState(void);
void intoMirrorMovementState(void);
void exitMirrorMovementState(void);
unsigned int checkConditonOfMirrorMovementState(void);
void runMirrorMovementState(void);

#endif
