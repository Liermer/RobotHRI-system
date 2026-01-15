/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file os_task.h
 * @brief      This is the header file of os_task.c, definitios of all task
 *             structure
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Nov.22, 2017
 * @version    Rehab v1.0.0.0
 */
#ifndef __OS_TASK_H__
#define __OS_TASK_H__

/**
 * @brief task status definition
 */
typedef enum OS_TASK_STATUS_
{
    TSK_NOT_INITIALIZED = 0,
    TSK_INITIALIZED,
    TSK_READY,
    TSK_SUSPEND,
    TSK_RUN
}OS_TaskStatus;

/**
 * @brief      task definition
 */
typedef struct OS_TASK_
{
    char name[32];                        ///< task name
    unsigned int id;                        ///<  task id
    unsigned int period;                ///< period time for task running, ms
    unsigned int priority;              ///< unsigned int number
    OS_TaskStatus status;            ///< task status
    struct OS_TASK_ *next_task; 
    struct OS_TASK_ *next_ready_task; 

    void (*init)(void);                   ///< task initialize function
    void (*run)(void);                  ///< task run function
    void (*exit)(void);                 ///< task exit function
}OS_Task;

int os_initializeTask(OS_Task *task,
                    const char name[32],
                    const unsigned int id,
                    const unsigned period,
                    const unsigned int prioity,
                    void (*initFunc)(void),
                    void (*runFunc)(void),
                    void (*exitFunc)(void));

#endif
