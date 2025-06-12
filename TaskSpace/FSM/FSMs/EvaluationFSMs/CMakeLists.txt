include_directories(.)
include_directories(${FSM_BASE_DIR})

aux_source_directory(. DIR_SRCS_EVALUATION_FSMS)
add_library(EvaluationFSMs ${DIR_SRCS_EVALUATION_FSMS})
#target_link_libraries(EvaluationFSMs)
