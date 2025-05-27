#ifndef __STANDING_UP_STATE_H__
#define __STANDING_UP_STATE_H__

extern FSMState g_standing_up_state;

void initialStandingUpState(void);
void intoStandingUpState(void);
void exitStandingUpState(void);
unsigned int checkConditonOfStandingUpState(void);
void runStandingUpState(void);

#endif
