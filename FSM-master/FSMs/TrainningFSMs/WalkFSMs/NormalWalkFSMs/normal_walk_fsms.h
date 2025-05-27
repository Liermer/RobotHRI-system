#ifndef __NORMAL_WALK_FSMS_H__
#define __NORMAL_WALK_FSMS_H__

typedef enum
{
    NORMAL_WALK_FSM_ID_NONE = 0, // kept by default
}NormalNormalWalkFSMID;

extern FSMState g_normal_walk_state;

void initialNormalWalkState(void);
void intoNormalWalkState(void);
void exitNormalWalkState(void);
unsigned int checkConditonOfNormalWalkState(void);
void runNormalWalkState(void);

#endif
