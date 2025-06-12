#include "os_include.h"
#include "task_manager.h"

extern OS_TaskManager g_os_task_manager;

#define OS_STD_IN_OUT_ENABLE 1

void main(void)
{
    initialTaskManager();

    os_scheduler(&g_os_task_manager);

    return 1;
}