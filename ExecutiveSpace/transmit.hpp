/*
 * @Description:
 * @Author: kx zhang
 * @Date: 2022-09-20 11:17:58
 * @LastEditTime: 2022-11-13 17:16:18
 */
#ifndef TRANSMIT_H
#define TRANSMIT_H

#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include "config.h"
#include "ethercat.h"
#include "sys/time.h"

typedef enum
{
    FULL_RES = 1,   //位置;速度;电流;温度
    POS_RES  = 2,   //位置
    SPEED_RES = 3,   //速度
    CONFIG_RES = 4,
    INQUIRED_RES = 5,
} EtherCAT_Response_Type;

void EtherCAT_Transmit();
void EtherCAT_Init(char *ifname);
void EtherCAT_Run();
void EtherCAT_Command_Set(float desired_angle_hip_left, float desired_angle_knee_left, float desired_angle_ankle_left, float desired_angle_hip_right, float desired_angle_knee_right, float desired_angle_ankle_right);
void EtherCAT_Motor_get();
void EtherCAT_Data_Get();

extern float current_angle;
extern float desired_angle_hip_left;
extern float desired_angle_knee_left;
extern float desired_angle_ankle_left;

extern float desired_angle_hip_right;
extern float desired_angle_knee_right;
extern float desired_angle_ankle_right;
// (array `desired_angle` intentionally omitted here — use the named `desired_angle_*` symbols below)

extern EtherCAT_Msg Rx_Message[4];
extern EtherCAT_Msg Tx_Message[4];

#endif // PROJECT_RT_ETHERCAT_H