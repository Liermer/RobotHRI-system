#include "unistd.h"
#include "stdio.h"
#include "FSM.h"
#include "top_fsms.h"

extern FSM g_top_fsms;

void main(void)
{
    printf("FSM test start ...\n");

    initializeTopFSMs();

    showFSM(&g_top_fsms);

    while(1)
    {
        runFSM(&g_top_fsms);
        sleep(1);
    }
}