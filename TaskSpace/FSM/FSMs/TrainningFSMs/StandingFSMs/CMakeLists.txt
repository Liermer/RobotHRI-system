include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

aux_source_directory(. DIR_SRCS_STANDING_FSMS)
add_library(StandingFSMs ${DIR_SRCS_STANDING_FSMS})
target_link_libraries(StandingFSMs)
