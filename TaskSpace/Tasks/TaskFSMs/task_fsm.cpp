#include "FSM.hpp"
#include "initialize_fsm.hpp"
#include "FSM_config.hpp"

extern FSM g_top_fsms;
extern int g_current_fsm_state;

void initializeTaskFSM(void)
{
    printf("initialze taskFSM\n");
    #ifdef FSM_DEBUG_WRITE_FILE
    create_log_file();
    #endif
    initializeFSMs();
}

void runTaskFSM(void)
{
    runFSM(&g_top_fsms);
}

void exitTaskFSM(void)
{
}
