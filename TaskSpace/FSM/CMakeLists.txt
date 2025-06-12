include_directories(.)
include_directories(${FSM_DIR}/FSMBase)
add_subdirectory(${FSM_DIR}/FSMBase)

include_directories(${FSM_DIR}/FSMs)
add_subdirectory(${FSM_DIR}/FSMs)


aux_source_directory(. DIR_SRCS_FSM)
add_library(FSM ${DIR_SRCS_FSM})
target_link_libraries(FSM FSMBase FSMs)