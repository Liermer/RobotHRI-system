#ifndef __DOUBLE_STANCE_FSMS_H__
#define __DOUBLE_STANCE_FSMS_H__

#include "mujoco_shared.hpp"
#include <Eigen/Dense>
#include <string>
#include <vector>
#include "CSV2Eigen/CSV2Eigen.hpp"  
#include "walk_fsms.hpp"

typedef enum
{
    DOUBLE_STANCE_FSM_ID_NONE = 0, // kept by default
}DoubleStanceFSMID;

extern FSMState g_double_stance_state;

extern CSV2Eigen::DataProcessor double_stance_dataProcessor; 

void initialDoubleStanceState(void);
void intoDoubleStanceState(void);
void exitDoubleStanceState(void);
unsigned int checkConditonOfDoubleStanceState(void);
void runDoubleStanceState(void);

#endif
