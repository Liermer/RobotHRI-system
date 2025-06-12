#ifndef __SYSTEM_CHECK_STATE_H__
#define __SYSTEM_CHECK_STATE_H__

extern FSMState g_system_check_state;

void initialSystemCheckState(void);
void intoSystemCheckState(void);
void exitSystemCheckState(void);
unsigned int checkConditonOfSystemCheckState(void);
void runSystemCheckState(void);

#endif
