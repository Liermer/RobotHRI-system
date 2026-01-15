#ifndef __UPSLOPES_WALK_FSMS_H__
#define __UPSLOPES_WALK_FSMS_H__

// #include "mujoco_shared.hpp"
#include "motor_connection.hpp"
#include <Eigen/Dense>
#include <string>
#include <vector>
#include "CSV2Eigen/CSV2Eigen.hpp"  
#include "walk_fsms.hpp"

typedef enum
{
    UPSLOPES_WALK_FSM_ID_NONE = 0, // kept by default
}UpSlopesWalkFSMID;

extern FSMState g_upslopes_walk_state;

extern CSV2Eigen::DataProcessor upslopes_walk_dataProcessor; 

void initialUpSlopesWalkState(void);
void intoUpSlopesWalkState(void);
void exitUpSlopesWalkState(void);
unsigned int checkConditonOfUpSlopesWalkState(void);
void runUpSlopesWalkState(void);

#endif
