#include "FSM_config.hpp"
#include "FSM.hpp"
#include "normal_walk_fsms.hpp"
#include "double_stance_fsms.hpp"
#include "upstairs_walk_fsms.hpp"
#include "downstairs_walk_fsms.hpp"
#include "upslopes_walk_fsms.hpp"
#include "downslopes_walk_fsms.hpp"
#include "steppingstones_walk_fsms.hpp"
#include "trainning_fsms.hpp"
#include "walk_fsms.hpp"
#include "FSM_state.hpp"
#include "mujoco_shared.hpp"

FSMState g_walk_state = {0};
FSM g_walk_fsms = {0};

static void showWalkFSMs()
{
    showFSM(&g_walk_fsms);
}

void initialWalkState(void)
{
    printf("initialize walk state\n");

    initializeFSMState(&g_normal_walk_state, "NormalWalkState", WALK_FSM_ID_NORMAL_WALK, MULT_STATES, initialNormalWalkState, intoNormalWalkState, exitNormalWalkState, checkConditonOfNormalWalkState, runNormalWalkState);
    initializeFSMState(&g_double_stance_state, "DoubleStanceState", WALK_FSM_ID_DOUBLE_STANCE, MULT_STATES, initialDoubleStanceState, intoDoubleStanceState, exitDoubleStanceState, checkConditonOfDoubleStanceState, runDoubleStanceState);
    initializeFSMState(&g_upstairs_walk_state, "UpStairsWalkState", WALK_FSM_ID_UPSTAIRS_WALK, MULT_STATES, initialUpStairsWalkState, intoUpStairsWalkState, exitUpStairsWalkState, checkConditonOfUpStairsWalkState, runUpStairsWalkState);            
    initializeFSMState(&g_downstairs_walk_state, "DownStairsWalkState", WALK_FSM_ID_DOWNSTAIRS_WALK, MULT_STATES, initialDownStairsWalkState, intoDownStairsWalkState, exitDownStairsWalkState, checkConditonOfDownStairsWalkState, runDownStairsWalkState);
    initializeFSMState(&g_upslopes_walk_state, "UpSlopesWalkState", WALK_FSM_ID_UPSLOPES_WALK, MULT_STATES, initialUpSlopesWalkState, intoUpSlopesWalkState, exitUpSlopesWalkState, checkConditonOfUpSlopesWalkState, runUpSlopesWalkState);
    initializeFSMState(&g_downslopes_walk_state, "DownSlopesWalkState", WALK_FSM_ID_DOWNSLOPES_WALK, MULT_STATES, initialDownSlopesWalkState, intoDownSlopesWalkState, exitDownSlopesWalkState, checkConditonOfDownSlopesWalkState, runDownSlopesWalkState);
    initializeFSMState(&g_steppingstones_walk_state, "SteppingStonesWalkState", WALK_FSM_ID_STEPPINGSTONES_WALK, MULT_STATES, initialSteppingStonesWalkState, intoSteppingStonesWalkState, exitSteppingStonesWalkState, checkConditonOfSteppingStonesWalkState, runSteppingStonesWalkState);

    initializeFSM(&g_walk_fsms, "WalkFSMs");

    addStateToFSM(&g_walk_fsms, &g_normal_walk_state);
    addStateToFSM(&g_walk_fsms, &g_double_stance_state);
    addStateToFSM(&g_walk_fsms, &g_upstairs_walk_state);
    addStateToFSM(&g_walk_fsms, &g_downstairs_walk_state);
    addStateToFSM(&g_walk_fsms, &g_upslopes_walk_state);
    addStateToFSM(&g_walk_fsms, &g_downslopes_walk_state);
    addStateToFSM(&g_walk_fsms, &g_steppingstones_walk_state);

    // initialize all the states in FSMs
    initialStatesInFSM(&g_walk_fsms);

    g_walk_fsms.current_state = &g_double_stance_state;
    g_walk_state.showFSMs = showWalkFSMs;
    g_walk_state.state_status = STATE_INITIALIZED;
}

void intoWalkState(void)
{
    g_current_fsm_state = G_STATE_TRAIN_WALKING;
    printf("into walk state\n");
}

void exitWalkState(void)
{
    printf("exit walk state\n");
}

unsigned int checkConditonOfWalkState(void)
{
    // printf("check conditon of walk state\n");
        return TRAINNING_FSM_ID_NONE;
}

void runWalkState(void)
{
    #ifdef FSM_STD_IN_OUT_ENABLE
    // printf("running walk fsms...\n");
    #endif
    runFSM(&g_walk_fsms);
}
