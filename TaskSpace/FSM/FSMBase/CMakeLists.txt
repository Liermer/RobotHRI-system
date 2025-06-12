include_directories(.)
aux_source_directory(. DIR_SRCS_FSM_BASE)
add_library(FSMBase ${DIR_SRCS_FSM_BASE})
target_link_libraries(FSMBase)
