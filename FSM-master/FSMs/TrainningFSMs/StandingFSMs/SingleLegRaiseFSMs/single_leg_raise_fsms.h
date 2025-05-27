#ifndef __SINGLE_LEG_RAISE_FSMS_H__
#define __SINGLE_LEG_RAISE_FSMS_H__

typedef enum
{
    SINGLE_LEG_RAISE_FSM_ID_NONE=0, // kept by default
}SingleLegRaiseFSMID;

extern FSMState g_single_leg_raise_state;

void initialSingleLegRaiseState(void);
void intoSingleLegRaiseState(void);
void exitSingleLegRaiseState(void);
unsigned int checkConditonOfSingleLegRaiseState(void);
void runSingleLegRaiseState(void);

#endif
