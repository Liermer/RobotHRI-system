include_directories(${FSM_DIR})
include_directories(${FSM_DIR}/FSMBase)

aux_source_directory(. DIR_SRCS_TASK_FSM)
add_library(TaskFSMs ${DIR_SRCS_TASK_FSM})
target_link_libraries(TaskFSMs FSM )

