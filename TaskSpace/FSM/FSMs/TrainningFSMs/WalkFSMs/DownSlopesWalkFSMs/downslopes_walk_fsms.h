#ifndef __DOWNSLOPES_WALK_FSMS_H__
#define __DOWNSLOPES_WALK_FSMS_H__

typedef enum
{
    DOWNSLOPES_WALK_FSM_ID_NONE = 0, // kept by default
}DownSlopesWalkFSMID;

extern FSMState g_downslopes_walk_state;

void initialDownSlopesWalkState(void);
void intoDownSlopesWalkState(void);
void exitDownSlopesWalkState(void);
unsigned int checkConditonOfDownSlopesWalkState(void);
void runDownSlopesWalkState(void);

#endif
