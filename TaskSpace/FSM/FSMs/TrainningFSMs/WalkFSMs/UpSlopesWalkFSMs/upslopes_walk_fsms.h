#ifndef __UPSLOPES_WALK_FSMS_H__
#define __UPSLOPES_WALK_FSMS_H__

typedef enum
{
    UPSLOPES_WALK_FSM_ID_NONE = 0, // kept by default
}UpSlopesWalkFSMID;

extern FSMState g_upslopes_walk_state;

void initialUpSlopesWalkState(void);
void intoUpSlopesWalkState(void);
void exitUpSlopesWalkState(void);
unsigned int checkConditonOfUpSlopesWalkState(void);
void runUpSlopesWalkState(void);

#endif
