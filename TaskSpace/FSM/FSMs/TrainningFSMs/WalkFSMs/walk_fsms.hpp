#ifndef __WALK_FSMS_H__
#define __WALK_FSMS_H__

typedef enum
{
    WALK_FSM_ID_NONE = 0, // kept by default
    WALK_FSM_ID_NORMAL_WALK,
    WALK_FSM_ID_DOUBLE_STANCE,
    WALK_FSM_ID_UPSTAIRS_WALK,
    WALK_FSM_ID_DOWNSTAIRS_WALK,
    WALK_FSM_ID_UPSLOPES_WALK,
    WALK_FSM_ID_DOWNSLOPES_WALK,
    WALK_FSM_ID_STEPPINGSTONES_WALK
}WalkFSMID;

extern FSMState g_walk_state;

void initialWalkState(void);
void intoWalkState(void);
void exitWalkState(void);
unsigned int checkConditonOfWalkState(void);
void runWalkState(void);

#endif
