/**
 * COPYRIGHT NOTICE Copyright (C) 2017, Buffalo Robot Tech.co, Ltd All rights
 * reserved.
 *
 * @file os_task_manager.c
 * @brief      This is part of rehab exo skeleton's os task manager, all task
 *             manage functions can be found here
 *
 * @author     chauby 
 * @email chaubyZou@163.com
 * @date       Nov.22, 2017
 * @version    Rehab v1.0.0.0
 */
#include "os_config.h"
#include "os_task.h"
#include "string.h"
#include "os_task_manager.h"
/*-------------------debug----------*/
// #include "hmi_data.h"
// #include "single_joint_movement_fsms.h"

#define OS_MAX_TASK_NUM 50

/**
 * @brief      initialize os task manager
 *
 * @param      task_manager  task manager
 * @param      name32        task name
 *
 * @return     TRUE/FALSE, TRUE: initialized successful FALSE: initialized  failed
 */
int os_initializeTaskManager(OS_TaskManager *task_manager, char name[32])
{
    if(NULL == task_manager)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS Initialize the task manager errror, task_manager is NULL\n");
        #endif
        return FALSE;
    }

    strcpy(task_manager->name, name);
    task_manager->time_tick = 0;
    task_manager->last_time_tick = task_manager->time_tick;
    task_manager->current_task = NULL;
    task_manager->task_num = 0;
    task_manager->task_queue_head = NULL;
    task_manager->ready_task_queue_head = NULL;
    task_manager->ready_task_num = 0;

    return TRUE;
}

/**
 * @brief      add the new task into task manager
 *
 * @param      task_manager  task manager
 * @param      new_task      new task
 *
 * @return     FALSE/TRUE, FALSE: added failed TRUE: added successful
 */
int os_addTaskToTaskManager(OS_TaskManager *task_manager, OS_Task *new_task)
{
    OS_Task *task_queue_head;
    if(NULL == task_manager)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS task manager add task errror, task_manager is NULL\n");
        #endif
        return FALSE;
    }

    if(NULL == new_task)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS task manager add task errror, new_task is NULL\n");
        #endif
        return FALSE;
    }

    if(task_manager->task_queue_head == NULL)
    {
        task_manager->task_queue_head = new_task;
        task_manager->task_num++;
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("add %s into %s's queue head\n", new_task->name, task_manager->name);
        #endif
        return TRUE;
    }
    else
    {
        // check if the task is in task manager now, and check the priority
        task_queue_head = task_manager->task_queue_head;
        while(task_queue_head != NULL)
        {
            if(0 == strcmp(task_queue_head->name, new_task->name)) 
            {
                #ifdef OS_STD_IN_OUT_ENABLE
                printf("OS task manager add task error: %s is exist in %s\n", new_task->name, task_manager->name);
                #endif
                return FALSE;
            }
            else if(task_queue_head->id == new_task->id)
            {
                #ifdef OS_STD_IN_OUT_ENABLE
                printf("OS task manager add task error: %s has the same task id with %s\n", new_task->name, task_queue_head->name);
                #endif
                return FALSE;
            }
            else if(task_queue_head->priority == new_task->priority)
            {
                #ifdef OS_STD_IN_OUT_ENABLE
                printf("OS task manager add task error: %s has the same priority with %s\n", new_task->name, task_queue_head->name);
                #endif
                return FALSE;
            }
            task_queue_head = task_queue_head->next_task;
        }

        // check task num
        if(task_manager->task_num >= OS_MAX_TASK_NUM)
        {
            #ifdef OS_STD_IN_OUT_ENABLE
            printf("can not add task into queue, %s's task queue is full\n", task_manager->name);
            #endif
            return FALSE;
        }
        else
        {
            // reset task queue head
            task_queue_head = task_manager->task_queue_head;
            while(task_queue_head->next_task != NULL)
            {
                task_queue_head = task_queue_head->next_task;
            }

            task_queue_head->next_task = new_task;
            task_manager->task_num++;
            #ifdef OS_STD_IN_OUT_ENABLE
            printf("add %s into %s's queue rear\n", new_task->name, task_manager->name);
            #endif
        }
    }

    return TRUE;
}

/**
 * @brief      add the ready task into task redy queue
 *
 * @param      task_manager  task manage
 * @param      ready_task    ready task
 *
 * @return     description_of_the_return_value
 */
void os_addReadyTaskToQueue(OS_TaskManager *task_manager, OS_Task *ready_task)
{
    OS_Task *ready_task_queue_head;
    OS_Task *current_task;
    if(NULL == task_manager)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS task manager add task errror, task_manager is NULL\n");
        #endif
        return;
    }

    if(NULL == ready_task)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS task manager add ready task errror, ready_task is NULL\n");
        #endif
        return;
    }

    // ready task queue is empty
    if(task_manager->ready_task_queue_head == NULL)
    {
        task_manager->ready_task_queue_head = ready_task;
        task_manager->ready_task_num++;
        return;
    }
    else
    {
        if(task_manager->ready_task_num >= OS_MAX_TASK_NUM)
        {
            #ifdef OS_STD_IN_OUT_ENABLE
            printf("can not add ready task into queue, %s's ready task queue is full\n", task_manager->name);
            #endif
            return;
        }
        else
        {
            //check if the task is now in ready queue
            ready_task_queue_head = task_manager->ready_task_queue_head;
            while(ready_task_queue_head != NULL)
            {
                if(ready_task_queue_head->id == ready_task->id)
                {
                    #ifdef OS_STD_IN_OUT_ENABLE
                    printf("add %s to ready queue error, it is exist in %s's ready queue\n", ready_task->name, task_manager->name);
                    #endif
                    return;
                }

                ready_task_queue_head = ready_task_queue_head->next_ready_task;
            }

            //reset the task queue to queue head
            ready_task_queue_head = task_manager->ready_task_queue_head;

            // the ready task has the top priority, it will be added to ready queue head
            if(ready_task_queue_head->priority > ready_task->priority)
            {
                ready_task->next_ready_task = task_manager->ready_task_queue_head;
                task_manager->ready_task_queue_head = ready_task;
                task_manager->ready_task_num++;
            }
            else
            {
                current_task = ready_task_queue_head->next_ready_task;
                while(current_task != NULL)
                {
                    // the ready task has the higher priority than current task
                    if(current_task->priority > ready_task->priority)
                    {
                        ready_task_queue_head->next_ready_task = ready_task;
                        ready_task->next_ready_task = current_task;
                        task_manager->ready_task_num++;
                        return;
                    }
                    else
                    {
                        ready_task_queue_head = ready_task_queue_head->next_ready_task;
                        current_task = ready_task_queue_head->next_ready_task;
                    }
                }

                // ready task will be put at the rear of ready task queue
                ready_task_queue_head->next_ready_task = ready_task;
                task_manager->ready_task_num++;
            }
        }
    }
}

/**
 * @brief      remove the task from task manager's queue
 *
 * @param      task_manager  task manager
 * @param      name32        task's name that to be removed
 *
 * @return     none 
 */
void os_removeTaskFromTaskManager(OS_TaskManager *task_manager, const char name[32])
{
    OS_Task *task_queue_head;
    OS_Task *current_task;
    if(NULL == task_manager)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS task manager add task errror, task_manager is NULL\n");
        #endif
        return;
    }

    task_queue_head = task_manager->task_queue_head;
    current_task = task_queue_head->next_task;

    if(task_queue_head == NULL)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("the task queue is NULL\n");
        #endif
        return;
    }
    else
    {
        if(strcmp(task_queue_head->name, name) == 0)
        {
            task_manager->task_queue_head = task_queue_head->next_task;
            task_manager->task_num--;
        }
        else
        {
            while(current_task != NULL)
            {
                if(strcmp(current_task->name, name) == 0)
                {
                    task_queue_head->next_task = current_task->next_task;
                    task_manager->task_num--;
                    #ifdef OS_STD_IN_OUT_ENABLE
                    printf("OS remove the task:%s from %s\n", name, task_manager->name);
                    #endif
                    return;
                }

                task_queue_head = task_queue_head->next_task;
                current_task = task_queue_head->next_task;
            }

            #ifdef OS_STD_IN_OUT_ENABLE
            printf("OS there is no task named %s in %s\n", name, task_manager->name);
            #endif
        }
    }
}

/**
 * @brief      find the ready task by it's period in task manager's queue
 *
 * @param      task_manager  task manager
 *
 * @return     none
 */
void os_findReadyTask(OS_TaskManager *task_manager)
{
    // time tick is not updated
    if(task_manager->last_time_tick > task_manager->time_tick)
    {
        return;
    }
    //TODO: else if(task_manager->time_tick > 10000) // set the max time tick, if timer's period is 1ms, then we have 49 days to count

    task_manager->last_time_tick = task_manager->time_tick;

    if(NULL == task_manager)
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS find ready task errror, task_manager is NULL\n");
        #endif
        return;
    }

    OS_Task *current_task = task_manager->task_queue_head;

    while(current_task != NULL)
    {
        if(task_manager->time_tick % current_task->period == 0)
        {
            current_task->next_ready_task = NULL;
            os_addReadyTaskToQueue(task_manager, current_task);
            #ifdef OS_STD_IN_OUT_ENABLE
            printf("%s is ready, add to %s's task ready queue\n", current_task->name, task_manager->name);
            #endif
        }

        current_task = current_task->next_task;
    }
}

/**
 * @brief      os task manager scheduler, it shoudld be called by main
 *             function's main loop
 *
 * @param      task_manager  task manager
 *
 * @return     none
 */
void os_scheduler(OS_TaskManager *task_manager)
{
    if(NULL == task_manager)
    {
        // #ifdef OS_STD_IN_OUT_ENABLE
        printf("OS task manager scheduler run errror, task_manager is NULL\n");
        // #endif
        return;
    }

    while(1)
    {
        // find the ready task
        os_findReadyTask(task_manager);
        // printf("if ready %d \n",g_hmi_robot_status.SYS_CHECK_ALL_FINISH);

        OS_Task *current_ready_task = task_manager->ready_task_queue_head;
        task_manager->current_task = current_ready_task;

        // printf("current_ready_task is %s\n", current_ready_task->name);
        if(current_ready_task != NULL)
        {
            // #ifdef OS_STD_IN_OUT_ENABLE
            // printf("---------------total:%d, ready:%d\n", task_manager->task_num, task_manager->ready_task_num);
            // #endif
            current_ready_task->run();
            // current_ready_task->Exit(); //TODO: release the resource of task
            if(task_manager->ready_task_num > 0)
            {
                task_manager->ready_task_num--;
                task_manager->ready_task_queue_head = task_manager->ready_task_queue_head->next_ready_task;
            }
            else
            {
                #ifdef OS_STD_IN_OUT_ENABLE
                printf("run task error: ready task num can't below zero\n");
                #endif
            }

        }
    }
}
