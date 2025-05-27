include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

aux_source_directory(. DIR_SRCS_SINGLE_LEG_RAISE_FSMS)
add_library(SingleLegRaiseFSMs ${DIR_SRCS_SINGLE_LEG_RAISE_FSMS})
#target_link_libraries(SingleLegRaiseFSMs)
