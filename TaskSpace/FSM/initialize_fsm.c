#include "FSM_config.h"
#include "FSM.h"
#include "top_fsms.h"
#include "initialize_fsm.h"

extern FSM g_top_fsms;

void initializeFSMs(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("initialize FSMs ...\n");
    #endif

    initializeTopFSMs();

    // showFSM(&g_top_fsms);
}
