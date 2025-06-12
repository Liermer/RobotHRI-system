#ifndef __DOWNSTAIRS_WALK_FSMS_H__
#define __DOWNSTAIRS_WALK_FSMS_H__

typedef enum
{
    DOWNSTAIRS_WALK_FSM_ID_NONE = 0, // kept by default
}DownStairsWalkFSMID;

extern FSMState g_downstairs_walk_state;

void initialDownStairsWalkState(void);
void intoDownStairsWalkState(void);
void exitDownStairsWalkState(void);
unsigned int checkConditonOfDownStairsWalkState(void);
void runDownStairsWalkState(void);

#endif
