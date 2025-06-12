#ifndef __UPSTAIRS_WALK_FSMS_H__
#define __UPSTAIRS_WALK_FSMS_H__

typedef enum
{
    UPSTAIRS_WALK_FSM_ID_NONE = 0, // kept by default
}UpStairsWalkFSMID;

extern FSMState g_upstairs_walk_state;

void initialUpStairsWalkState(void);
void intoUpStairsWalkState(void);
void exitUpStairsWalkState(void);
unsigned int checkConditonOfUpStairsWalkState(void);
void runUpStairsWalkState(void);

#endif
