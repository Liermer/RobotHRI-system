#include "FSM_config.hpp"
#include "FSM.hpp"
#include "seated_keep_fsms.hpp"

FSMState g_seated_keep_state = {0};
FSM g_seated_keep_fsms = {0};

static void showSeatedKeepFSMs()
{
    showFSM(&g_seated_keep_fsms);
}

void initialSeatedKeepState(void)
{
    initializeFSM(&g_seated_keep_fsms, "SeatedKeepFSMs");
    g_seated_keep_state.showFSMs = showSeatedKeepFSMs;
}

void intoSeatedKeepState(void)
{
}

void exitSeatedKeepState(void)
{
}

unsigned int checkConditonOfSeatedKeepState(void)
{
        return 0;
}

void runSeatedKeepState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running seated keep fsms...\n");
    #endif
}
