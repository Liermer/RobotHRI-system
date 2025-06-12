/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file os_task.c
 * @brief      This is the header file of os task, definitios of all task
 *             structure
 *
 * @author     chauby 
 * @email    chaubyZou@163.com
 * @date       Nov.22, 2017
 * @version    Rehab v1.0.0.0
 */
#include <string.h>
#include "os_config.h"
#include "os_task.h"

/**
 * @brief      initialize the task
 *
 * @param      task      The task
 * @param      name32    The name 32
 * @param      id        The task id
 * @param      period    The period
 * @param      priority  The priority
 * @param      initFunc  The initialize function of task
 * @param      runFunc  The running function of task
 * @param      exitFunc  The exit function of task
 *
 * @return     TRUE/FALSE
 */
int os_initializeTask(OS_Task *task,
                    const char name[32],
                    const unsigned int id,
                    const unsigned period,
                    const unsigned int priority,
                    void (*initFunc)(void),
                    void (*runFunc)(void),
                    void (*exitFunc)(void))
{
    if(NULL == task)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS Initialize task error, the task pointer is NULL\n");
        #endif

        return FALSE;
    }

    task->status = TSK_NOT_INITIALIZED;
    memcpy(task->name, name, strlen(name));
    task->id = id;
    task->period = period;
    task->priority= priority;
    task->next_task = NULL;
    task->next_ready_task = NULL;

    task->init = initFunc;
    task->run = runFunc;
    task->exit = exitFunc;

     // call the initialize function of each task to initialize the own  task information
    task->init(); 

    task->status = TSK_INITIALIZED;

    return TRUE;
}
