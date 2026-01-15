#ifndef __SITTING_DOWN_STATE_H__
#define __SITTING_DOWN_STATE_H__

extern FSMState g_sitting_down_state;

void initialSittingDownState(void);
void intoSittingDownState(void);
void exitSittingDownState(void);
unsigned int checkConditonOfSittingDownState(void);
void runSittingDownState(void);

#endif
