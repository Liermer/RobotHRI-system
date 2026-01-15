#ifndef MOTOR_CONNECTION_HPP
#define MOTOR_CONNECTION_HPP

#include <atomic>
#include <stdio.h>
// 请确保路径正确，如果报错找不到文件，请调整 ../../ 的层级
#include "../../mujoco_RGBD/include/mujoco_shared.hpp" 
#include "motor_control.hpp"

// ==========================================
// 全局原子变量 (线程安全)
// ==========================================
// 这种类型支持 .load() 和 .store() 方法，FSM 中已经使用了这些方法
extern std::atomic<bool> g_walk_cmd;
extern std::atomic<int> g_user_mode;

// ==========================================
// 共享状态变量 (加 volatile 防止编译器优化)
// ==========================================
// 标记 FSM 是否正在控制电机 (true=FSM控制, false=主循环心跳控制)
extern volatile bool g_is_moving;

// 存储最后的姿态，用于在 FSM 动作结束时无缝衔接到心跳保持
extern volatile float g_last_hip_left;
extern volatile float g_last_knee_left;
extern volatile float g_last_ankle_left;
extern volatile float g_last_hip_right;
extern volatile float g_last_knee_right;
extern volatile float g_last_ankle_right;

// ==========================================
// 外部引用
// ==========================================
// 注意：如果 motor_control.hpp 里已经声明了 rv_motor_msg，
// 这里千万不要再声明，否则会报 "conflicting declaration" 错误。
// 如果 motor_control.hpp 没声明，则取消下面这行的注释：
// extern OD_Motor_Msg rv_motor_msg[10]; 

// ==========================================
// 函数接口
// ==========================================

// 按键 / 终端接口
int readKey();
void setNonBlockingMode();
void key_system();

// motor control 接口
void motor_control_init();
void motor_control();
void motor_state_get();

// 发送函数
void motor_state_send(float desired_angle_hip_left, float desired_angle_knee_left, float desired_angle_ankle_left, float desired_angle_hip_right, float desired_angle_knee_right, float desired_angle_ankle_right);

// utility
void MotorSlow(float *rec , float target , float slow_Inc);

#endif // MOTOR_CONNECTION_HPP