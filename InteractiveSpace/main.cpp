#include "os_include.hpp"
#include "task_manager.hpp"
#include "perception.hpp"
#include "motor_connection.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <unordered_map>
#include <string>
#include <cmath>
#include <chrono>    

extern OS_TaskManager g_os_task_manager;

#define OS_STD_IN_OUT_ENABLE 1


void* scheduler_thread(void* arg) {
    os_scheduler(&g_os_task_manager);
    return NULL;
}

void* mujoco_perception_thread(void* arg) {
    mujoco_perception();
    return NULL;
}

void* motor_control_thread(void* arg) {
    motor_control();
    return NULL;
}

int main()
{   
    pthread_t os_scheduler_tid, mujoco_perception_tid, motor_control_tid;

    initialTaskManager();
    
    // 创建线程
    if (pthread_create(&os_scheduler_tid, NULL, scheduler_thread, NULL) != 0) {
        perror("创建调度器线程失败");
        return 1;
    }

    // if (pthread_create(&mujoco_perception_tid, NULL, mujoco_perception_thread, NULL) != 0) {
    //     perror("创建 mujoco_perception 线程失败");
    //     return 1;
    // }

    if (pthread_create(&motor_control_tid, NULL, motor_control_thread, NULL) != 0) {
        perror("创建 motor_control 线程失败");
        return 1;
    }

    while (true) {
        // 处理用户输入、UI更新等
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}