#include "FSM_config.h"
#include "FSM.h"
#include "normal_walk_fsms.h"
#include "mirror_walk_fsms.h"
#include "trainning_fsms.h"
#include "walk_fsms.h"

FSMState g_walk_state = {0};
FSM g_walk_fsms = {0};

static void showWalkFSMs()
{
    showFSM(&g_walk_fsms);
}

void initialWalkState(void)
{
    initializeFSMState(&g_normal_walk_state, "NormalWalkState", WALK_FSM_ID_NORMAL_WALK, MULT_STATES, initialNormalWalkState, intoNormalWalkState, exitNormalWalkState, checkConditonOfNormalWalkState, runNormalWalkState);
    initializeFSMState(&g_mirror_walk_state, "MirrorWalkState", WALK_FSM_ID_MIRROR_WALK, MULT_STATES, initialMirrorWalkState, intoMirrorWalkState, exitMirrorWalkState, checkConditonOfMirrorWalkState, runMirrorWalkState);

    initializeFSM(&g_walk_fsms, "WalkFSMs");

    addStateToFSM(&g_walk_fsms, &g_normal_walk_state);
    addStateToFSM(&g_walk_fsms, &g_mirror_walk_state);

    // initialize all the states in FSMs
    initialStatesInFSM(&g_walk_fsms);

    g_walk_state.showFSMs = showWalkFSMs;
}

void intoWalkState(void)
{
    printf("into walk state\n");
}

void exitWalkState(void)
{
    printf("exit walk state\n");
}

unsigned int checkConditonOfWalkState(void)
{
        return TRAINNING_FSM_ID_STANDING;
}

void runWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    printf("running walk fsms...\n");
    #endif
}
