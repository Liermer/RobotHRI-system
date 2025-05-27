#ifndef __SINGLE_LEG_STEP_FSMS_H__
#define __SINGLE_LEG_STEP_FSMS_H__

typedef enum
{
    SINGLE_LEG_STEP_FSM_ID_NONE=0, // kept by default
}SingleLegStepFSMID;

extern FSMState g_single_leg_step_state;

void initialSingleLegStepState(void);
void intoSingleLegStepState(void);
void exitSingleLegStepState(void);
unsigned int checkConditonOfSingleLegStepState(void);
void runSingleLegStepState(void);

#endif
