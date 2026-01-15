#ifndef __STANDING_FSMS_H__
#define __STANDING_FSMS_H__

typedef enum
{
	STANDING_FSM_ID_NONE=0, //kept by default
	STANDING_FSM_ID_SINGLE_LEG_RAISE,
	STANDING_FSM_ID_SINGLE_LEG_STEP
}StandingFSMID;

extern FSMState g_standing_state;

void initialStandingState(void);
void intoStandingState(void);
void exitStandingState(void);
unsigned int checkConditonOfStandingState(void);
void runStandingState(void);

#endif
