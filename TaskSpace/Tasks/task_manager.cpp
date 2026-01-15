#define OS_STD_IN_OUT_ENABLE

#include "os_include.hpp"
#include "task_fsm.hpp"
#include "task_manager.hpp"
#include <cstdlib>

OS_Task g_task_fsm = {0};

OS_TaskManager g_os_task_manager = {0};

void initialTaskManager(void)
{
    os_initializeTask(&g_task_fsm, "task_fsm", TSK_ID_FSM, 30,  TSK_PRI_3, initializeTaskFSM, runTaskFSM,   exitTaskFSM);//30

    os_initializeTaskManager(&g_os_task_manager, "os_task_manager");

    if(FALSE == os_addTaskToTaskManager(&g_os_task_manager, &g_task_fsm))
    {
        #ifdef OS_STD_IN_OUT_ENABLE
        printf("add task %s error, exit\n", g_task_fsm.name);
        #endif
        exit(0);
    }

}

