#ifndef __STEPPINGSTONES_WALK_FSMS_H__
#define __STEPPINGSTONES_WALK_FSMS_H__

typedef enum
{
    STEPPINGSTONES_WALK_FSM_ID_NONE = 0, // kept by default
}SteppingStonesWalkFSMID;

extern FSMState g_steppingstones_walk_state;

void initialSteppingStonesWalkState(void);
void intoSteppingStonesWalkState(void);
void exitSteppingStonesWalkState(void);
unsigned int checkConditonOfSteppingStonesWalkState(void);
void runSteppingStonesWalkState(void);

#endif
