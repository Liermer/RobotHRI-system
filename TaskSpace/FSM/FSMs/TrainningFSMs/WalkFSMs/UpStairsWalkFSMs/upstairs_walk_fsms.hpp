#ifndef __UPSTAIRS_WALK_FSMS_H__
#define __UPSTAIRS_WALK_FSMS_H__

// #include "mujoco_shared.hpp"
#include "motor_connection.hpp"
#include <Eigen/Dense>
#include <string>
#include <vector>
#include "CSV2Eigen/CSV2Eigen.hpp"  
#include "walk_fsms.hpp"

typedef enum
{
    UPSTAIRS_WALK_FSM_ID_NONE = 0, // kept by default
}UpStairsWalkFSMID;

extern FSMState g_upstairs_walk_state;

extern CSV2Eigen::DataProcessor upstairs_walk_dataProcessor; 

void initialUpStairsWalkState(void);
void intoUpStairsWalkState(void);
void exitUpStairsWalkState(void);
unsigned int checkConditonOfUpStairsWalkState(void);
void runUpStairsWalkState(void);

#endif
