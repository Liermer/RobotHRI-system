#ifndef __SYSTEM_FAILED_STATE_H__
#define __SYSTEM_FAILED_STATE_H__

extern FSMState g_system_failed_state;

void initialSystemFailedState(void);
void intoSystemFailedState(void);
void exitSystemFailedState(void);
unsigned int checkConditonOfSystemFailedState(void);
void runSystemFailedState(void);

#endif
