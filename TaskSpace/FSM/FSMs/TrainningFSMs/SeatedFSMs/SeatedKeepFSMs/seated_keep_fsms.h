#ifndef __SEATED_KEEP_FSMS_H__
#define __SEATED_KEEP_FSMS_H__

typedef enum
{
    SEATED_KEEP_FSM_ID_NONE=0, // kept by default
}SeatedKeepFSMID;

extern FSMState g_seated_keep_state;

void initialSeatedKeepState(void);
void intoSeatedKeepState(void);
void exitSeatedKeepState(void);
unsigned int checkConditonOfSeatedKeepState(void);
void runSeatedKeepState(void);

#endif
