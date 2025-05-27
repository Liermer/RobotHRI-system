include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

include_directories(SingleLegRaiseFSMs)
add_subdirectory(SingleLegRaiseFSMs)

include_directories(SingleLegStepFSMs)
add_subdirectory(SingleLegStepFSMs)

aux_source_directory(. DIR_SRCS_STANDING_FSMS)
add_library(StandingFSMs ${DIR_SRCS_STANDING_FSMS})
target_link_libraries(StandingFSMs SingleLegRaiseFSMs SingleLegStepFSMs)
