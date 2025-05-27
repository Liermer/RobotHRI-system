include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

aux_source_directory(. DIR_SRCS_SINGLE_LEG_STEP_FSMS)
add_library(SingleLegStepFSMs ${DIR_SRCS_SINGLE_LEG_STEP_FSMS})
#target_link_libraries(SingleLegStepFSMs)
