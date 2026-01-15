#ifndef __SEATED_FSMS_H__
#define __SEATED_FSMS_H__

typedef enum
{
    SEATED_FSM_ID_NONE=0, // kept by default
    SEATED_FSM_ID_SINGLE_JOINT_MOVEMENT,
    SEATED_FSM_ID_SINGLE_LEG_MOVEMENT
}SeatedFSMID;

extern FSMState g_seated_state;

void initialSeatedState(void);
void intoSeatedState(void);
void exitSeatedState(void);
unsigned int checkConditonOfSeatedState(void);
void runSeatedState(void);

#endif
