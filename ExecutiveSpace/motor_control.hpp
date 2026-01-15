/*
 * @Description:
 * @Author: kx zhang
 * @Date: 2022-09-20 09:45:09
 * @LastEditTime: 2022-11-13 17:16:19
 */
#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <inttypes.h>
#include <string.h>
#include <stdbool.h>
#include "config.h"
#include "math_ops.hpp"
#include "transmit.hpp"

#define param_get_pos 0x01
#define param_get_spd 0x02
#define param_get_cur 0x03
#define param_get_pwr 0x04
#define param_get_acc 0x05
#define param_get_lkgKP 0x06
#define param_get_spdKI 0x07
#define param_get_fdbKP 0x08
#define param_get_fdbKD 0x09

#define comm_ack 0x00
#define comm_auto 0x01

#define MODE_NORMAL_WALK 1
#define MODE_UP_SLOPE_WALK 2
#define MODE_DOWN_SLOPE_WALK 3
#define MODE_UP_STAIR_WALK 4
#define MODE_DOWN_STAIR_WALK 5
#ifndef WALK_MODE
#   define WALK_MODE MODE_NORMAL_WALK   /* default build‑time mode              */
#endif

#define LEFT 0
#define RIGHT 1

#define HIP 0
#define KNEE 1
#define ANKLE 2


typedef enum
{
    LH = 1,
    LK = 2,
    LA = 3,
    RH = 4,
    RK = 5,
    RA = 6,
} MotorLeg;

typedef struct
{
    uint16_t motor_id;
    uint8_t INS_code;  // instruction code.
    uint8_t motor_fbd; // motor CAN communication feedback.
} MotorCommFbd;

typedef struct
{
    uint16_t angle_actual_int;
    uint16_t angle_desired_int;
    int16_t speed_actual_int;
    int16_t speed_desired_int;
    int16_t current_actual_int;
    int16_t current_desired_int;
    float speed_actual_rad;
    float speed_desired_rad;
    float angle_actual_rad;
    float angle_desired_rad;
    uint16_t motor_id;
    uint8_t temperature;
    uint8_t error;
    float angle_actual_float;
    float speed_actual_float;
    float current_actual_float;
    float angle_desired_float;
    float speed_desired_float;
    float current_desired_float;
    float power;
    uint16_t acceleration;
    uint16_t linkage_KP;
    uint16_t speed_KI;
    uint16_t feedback_KP;
    uint16_t feedback_KD;
} OD_Motor_Msg;

typedef struct
{
    int id;
    float angle_limit_max;
    float angle_limit_min;
    float speed_limit;
    float current_limit;
} Motor_limit_t;

extern OD_Motor_Msg rv_motor_msg[10];
extern uint16_t motor_id_check;
extern Motor_limit_t motor_limit[2][3]; // [left/right][hip/knee/ankle]

void MotorIDReset(EtherCAT_Msg *TxMessage);
void MotorIDSetting(EtherCAT_Msg *TxMessage, uint16_t motor_id, uint16_t motor_id_new);
void MotorSetting(EtherCAT_Msg *TxMessage, uint16_t motor_id, uint8_t cmd);
void MotorCommModeReading(EtherCAT_Msg *TxMessage, uint16_t motor_id);
void MotorIDReading(EtherCAT_Msg *TxMessage);

void Motor_Setzero(EtherCAT_Msg *TxMessage,uint16_t passage,uint16_t motor_id);
void send_motor_ctrl_cmd(EtherCAT_Msg *TxMessage,uint8_t passage, uint16_t motor_id, float kp, float kd, float pos, float spd, float cur);
void set_motor_position(EtherCAT_Msg *TxMessage,uint8_t passage,uint16_t motor_id, float pos, uint16_t spd, uint16_t cur, uint8_t ack_status);
void set_motor_speed(EtherCAT_Msg *TxMessage,uint8_t passage, uint16_t motor_id, float spd, uint16_t cur, uint8_t ack_status);
void set_motor_cur_tor(EtherCAT_Msg *TxMessage,uint8_t passage, uint16_t motor_id, int16_t cur_tor, uint8_t ctrl_status, uint8_t ack_status);
void set_motor_acceleration(EtherCAT_Msg *TxMessage,uint8_t passage, uint16_t motor_id, uint16_t acc, uint8_t ack_status);
void set_motor_linkage_speedKI(EtherCAT_Msg *TxMessage,uint8_t passage,uint16_t motor_id, uint16_t linkage, uint16_t speedKI, uint8_t ack_status);
void set_motor_feedbackKP(EtherCAT_Msg *TxMessage,uint8_t passage, uint16_t motor_id, uint16_t fdbKP, uint8_t ack_status);
void get_motor_parameter(EtherCAT_Msg *TxMessage,uint8_t passage, uint16_t motor_id, uint8_t param_cmd);

void set_motor_speed_PI(EtherCAT_Msg *TxMessage, uint8_t passage, uint16_t motor_id, float kp, float ki);
void set_motor_position_PD(EtherCAT_Msg *TxMessage, uint8_t passage, uint16_t motor_id, float kp, float kd);

void RV_can_data_repack(EtherCAT_Msg *RxMessage, uint8_t comm_mode, uint8_t slave_id);

int ops_float_to_uint(float x, float x_min, float x_max, int bits);

#endif
