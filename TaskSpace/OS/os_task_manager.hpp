/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file os_task_manager.h
 * @brief      This is the header file of os_task_manager.c
 *
 * @author     chauby 
 * @email chaubyZou@163.com
 * @date       Nov.22, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __OS_TASK_MANAGER_H__
#define __OS_TASK_MANAGER_H__

 /**
  * @brief      definition of OS_TaskManager
  */
#include "os_task.hpp"
typedef struct OS_TASK_MANAGER_
{
    char name[32];                            ///< task manager's name
    unsigned long time_tick;               ///<  time coutn of task period
    unsigned int last_time_tick;       ///< last time tick
    OS_Task *current_task;              ///< current task  to run
    unsigned int task_num;              ///<  total task num
    unsigned int ready_task_num;  ///<  reayd task num
    
    OS_Task * task_queue_head;    ///<  task queue
    OS_Task * ready_task_queue_head;  ///< ready task queue
}OS_TaskManager;

int os_initializeTaskManager(OS_TaskManager *task_manager, char name[32]);
int os_addTaskToTaskManager(OS_TaskManager *task_manager, OS_Task *new_task);
void os_addReadyTaskToQueue(OS_TaskManager *task_manager, OS_Task *ready_task);
void os_removeTaskFromTaskManager(OS_TaskManager *task_manager, const char name[32]);
void os_findReadyTask(OS_TaskManager *task_manager);
void os_scheduler(OS_TaskManager *task_manager);

#endif
