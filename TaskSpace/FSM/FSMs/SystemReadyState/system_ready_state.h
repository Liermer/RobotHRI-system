#ifndef __SYSTEM_READY_STATE_H__
#define __SYSTEM_READY_STATE_H__

extern FSMState g_system_ready_state;

void initialSystemReadyState(void);
void intoSystemReadyState(void);
void exitSystemReadyState(void);
unsigned int checkConditonOfSystemReadyState(void);
void runSystemReadyState(void);

#endif
