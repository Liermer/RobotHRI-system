#ifndef __DOUBLE_STANCE_FSMS_H__
#define __DOUBLE_STANCE_FSMS_H__

typedef enum
{
    DOUBLE_STANCE_FSM_ID_NONE = 0, // kept by default
}DoubleStanceFSMID;

extern FSMState g_double_stance_state;

void initialDoubleStanceState(void);
void intoDoubleStanceState(void);
void exitDoubleStanceState(void);
unsigned int checkConditonOfDoubleStanceState(void);
void runDoubleStanceState(void);

#endif
