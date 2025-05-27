include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

include_directories(NormalWalkFSMs)
add_subdirectory(NormalWalkFSMs)

include_directories(MirrorWalkFSMs)
add_subdirectory(MirrorWalkFSMs)

aux_source_directory(. DIR_SRCS_WALK_FSMS)
add_library(WalkFSMs ${DIR_SRCS_WALK_FSMS})
target_link_libraries(WalkFSMs NormalWalkFSMs MirrorWalkFSMs)
