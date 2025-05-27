include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

include_directories(SingleJointMovementFSMs)
add_subdirectory(SingleJointMovementFSMs)

include_directories(SingleLegMovementFSMs)
add_subdirectory(SingleLegMovementFSMs)

include_directories(MirrorMovementFSMs)
add_subdirectory(MirrorMovementFSMs)

aux_source_directory(. DIR_SRCS_SEATED_FSMS)
add_library(SeatedFSMs ${DIR_SRCS_SEATED_FSMS})
target_link_libraries(SeatedFSMs SingleJointMovementFSMs SingleLegMovementFSMs MirrorMovementFSMs)
