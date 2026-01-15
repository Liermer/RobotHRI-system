#ifndef __FSM_STATE_H__
#define __FSM_STATE_H__

typedef enum {
    SINGLE_STATE,
    MULT_STATES
} StateType;

typedef enum {
    STATE_UNINITIALIZED = 0,
    STATE_INITIALIZED,
    STATE_RUNNING,
    STATE_END
}StateStatus;

typedef struct FSM_STATE_
{
    char name[32];
    int id;
    StateType state_type;
    StateStatus state_status;
    struct FSM_STATE_ *next_state;

    void (*initialState)(void);
    void (*intoState)(void);
    void (*exitState)(void);
    unsigned int (*checkCondition)(void);
    void (*runState)(void);
    void (*showFSMs)(void);
}FSMState;

void initializeFSMState(FSMState *fsm_state, 
                                        const char name[32], 
                                        const int id,
                                        const StateType state_type,
                                        void (*initialState)(void),
                                        void (*intoState)(void),
                                        void (*exitState)(void),
                                        unsigned int (*checkCondition)(void),
                                        void (*runState)(void));
void showState(FSMState *state);

#endif
