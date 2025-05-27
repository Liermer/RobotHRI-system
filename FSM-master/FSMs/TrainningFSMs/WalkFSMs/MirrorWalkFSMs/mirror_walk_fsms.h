#ifndef __MIRROR_WALK_FSMS_H__
#define __MIRROR_WALK_FSMS_H__

typedef enum
{
    MIRROR_WALK_FSM_ID_NONE = 0, // kept by default
}MirrorWalkFSMID;

extern FSMState g_mirror_walk_state;

void initialMirrorWalkState(void);
void intoMirrorWalkState(void);
void exitMirrorWalkState(void);
unsigned int checkConditonOfMirrorWalkState(void);
void runMirrorWalkState(void);

#endif
