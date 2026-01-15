#ifndef __NORMAL_WALK_FSMS_H__
#define __NORMAL_WALK_FSMS_H__

// #include "mujoco_shared.hpp"
#include "motor_connection.hpp"
#include <Eigen/Dense>
#include <string>
#include <vector>
#include "CSV2Eigen/CSV2Eigen.hpp"  
#include "walk_fsms.hpp"

typedef enum
{
    NORMAL_WALK_FSM_ID_NONE = 0, // kept by default
}NormalWalkFSMID;

extern FSMState g_normal_walk_state;

extern CSV2Eigen::DataProcessor normal_walk_dataProcessor; 

void initialNormalWalkState(void);
void intoNormalWalkState(void);
void exitNormalWalkState(void);
unsigned int checkConditonOfNormalWalkState(void);
void runNormalWalkState(void);

#endif
