/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file FSM.h
 * @brief      This is the header file of FSM
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Dec.06, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __FSM_H__
#define __FSM_H__

#include "FSM_state.hpp"

typedef struct
{
    char name[32];
    FSMState *current_state;
    FSMState *state_queue_head;

    void (*initializeFSM)(void);
    void (*exitFSM)(void);
    void (*runFSM)(void);
}FSM;

typedef enum ROBOT_CONFIG{
    NO_MODE = 0,
    DOUBLE_POWER_LEG,
    LEFT_POWER_LEG,
    RIGHT_POWER_LEG 
}RobotConfigMode;

typedef enum GLOBAL_FSM_STATE
{
    G_STATE_INITIALIZE = 0,                  // 0
    G_STATE_SYSTEM_CHECK,                    // 1
    G_STATE_DEVICE_LOST,                     // 2
    G_STATE_SYSTEM_FAILED,                   // 3
    G_STATE_SYSTEM_READY,                    // 4
    G_STATE_TOP_TRAINING,                    // 5
    G_STATE_TOP_EVALUATION,                  // 6
    G_STATE_TOP_SYSTEM_CALIBRATION,          // 7
    G_STATE_TRAIN_SEATED,                    // 8
    G_STATE_TRAIN_STANDING_UP,               // 9
    G_STATE_TRAIN_STANDING,                  // 10
    G_STATE_TRAIN_SITTING_DOWN,              // 11
    G_STATE_TRAIN_WALKING,                   // 12
    G_STATE_SEATED_KEEP,                     // 13
    G_STATE_SEATED_SINGLE_JOINT_MOVEMENT,    // 14
    G_STATE_SEATED_SINGLE_LEG_MOVEMENT,      // 15
    G_STATE_SEATED_MIRROR_MOVEMENT,          // 16
    G_STATE_STANDING_STANDING,               // 17
    G_STATE_STANDING_SINGLE_LEG_RAISING,     // 18
    G_STATE_STANDING_SINGLE_LEG_STEPPING,    // 19
    G_STATE_STANDING_MIRROR_LEG_RAISING,     // 20
    G_STATE_MIRROR_LEG_DOUBLE_STANCE,        // 21
    G_STATE_MIRROR_LEG_ASTANCE_NRAISING,     // 22
    G_STATE_MIRROR_LEG_NSTANCE_ARAISING,     // 23
    G_STATE_MIRROR_LEG_DSTANCE_NMOVED,       // 24
    G_STATE_WALKING_DOUBLE_STANCE,           // 25
    G_STATE_WALKING_NORMAL_WALKING,          // 26
    G_STATE_WALKING_MIRROR_WALKING,          // 27
    G_STATE_NORMAL_WALKING_DOUBLE_STANCE,    // 28
    G_STATE_NORMAL_WALKING_RSTANCE_LSWING,   // 29
    G_STATE_NORMAL_WALKING_LSTANCE_RSWING,   // 30
    G_STATE_NORMAL_WALKING_DSTANCE_RFORWARD, // 31
    G_STATE_NORMAL_WALKING_DSTANCE_LFORWARD, // 32
    G_STATE_MIRROR_WALKING_DOUBLE_STANCE,    // 33
    G_STATE_MIRROR_WALKING_ASTANCE_NSWING,   // 34
    G_STATE_MIRROR_WALKING_NSTANCE_ASWING,   // 35
    G_STATE_MIRROR_WALKING_DSTANCE_AFORWARD, // 36
    G_STATE_MIRROR_WALKING_DSTANCE_NFORWARD, // 37
    G_STATE_WALKING_UPSTAIRS_WALKING,        // 38
    G_STATE_UPSTAIRS_WALKING_DOUBLE_STANCE,  // 39 - 上樓梯行走雙腿支撐狀態 - 兩條腿同時支撐身體重量
    G_STATE_UPSTAIRS_WALKING_PSTANCE_SSWING, // 40 - 上樓梯行走主腿支撐次腿擺動狀態 - 主腿支撐身體重量,次腿向前擺動
    G_STATE_UPSTAIRS_WALKING_SSTANCE_PSWING, // 41 - 上樓梯行走次腿支撐主腿擺動狀態 - 次腿支撐身體重量,主腿向前擺動
    G_STATE_UPSTAIRS_WALKING_DSTANCE_SFORWARD, // 42 - 上樓梯行走雙腿支撐次腿前移狀態 - 雙腿支撐時次腿向前移動
    G_STATE_UPSTAIRS_WALKING_DSTANCE_PFORWARD, // 43 - 上樓梯行走雙腿支撐主腿前移狀態 - 雙腿支撐時主腿向前移動
    G_STATE_WALKING_DOWNSTAIRS_WALKING,      // 44
    G_STATE_DOWNSTAIRS_WALKING_DOUBLE_STANCE, // 45
    G_STATE_DOWNSTAIRS_WALKING_PSTANCE_SSWING, // 46
    G_STATE_DOWNSTAIRS_WALKING_SSTANCE_PSWING, // 47
    G_STATE_DOWNSTAIRS_WALKING_DSTANCE_SFORWARD, // 48
    G_STATE_DOWNSTAIRS_WALKING_DSTANCE_PFORWARD // 49

}GlobalFSMState;

extern int g_current_fsm_state;
extern RobotConfigMode g_robot_config_mode;

void initializeFSM(FSM *fsm, const char name[32]);
int addStateToFSM(FSM *fsm, FSMState *state);
int removeStateFromFSM(FSM *fsm, const unsigned int id);
void runFSM(FSM *fsm);
void initialStatesInFSM(FSM *fsm);
void showFSM(FSM *fsm);
FSMState* findStateByID(FSM* fsm, const unsigned int id);
FSMState* findStateByName(FSM* fsm, const char *name);

#endif
