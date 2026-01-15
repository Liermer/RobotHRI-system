#include "FSM_config.hpp"
#include "FSM.hpp"
#include "top_fsms.hpp"
#include "initialize_fsm.hpp"

extern FSM g_top_fsms;

void initializeFSMs(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("initialize FSMs ...\n");
    #endif

    initializeTopFSMs();

    // showFSM(&g_top_fsms);
}
