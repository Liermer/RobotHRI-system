#include <string.h>
#include "os_config.hpp"
#include "os_task.hpp"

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
