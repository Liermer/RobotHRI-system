include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

include_directories(NormalWalkFSMs)
add_subdirectory(NormalWalkFSMs)

include_directories(DoubleStanceFSMs)
add_subdirectory(DoubleStanceFSMs)

include_directories(UpStairsWalkFSMs)
add_subdirectory(UpStairsWalkFSMs)

include_directories(DownStairsWalkFSMs)
add_subdirectory(DownStairsWalkFSMs)

include_directories(UpSlopesWalkFSMs)
add_subdirectory(UpSlopesWalkFSMs)

include_directories(DownSlopesWalkFSMs)
add_subdirectory(DownSlopesWalkFSMs)

include_directories(SteppingStonesWalkFSMs)
add_subdirectory(SteppingStonesWalkFSMs)

aux_source_directory(. DIR_SRCS_WALK_FSMS)
add_library(WalkFSMs ${DIR_SRCS_WALK_FSMS})
target_link_libraries(WalkFSMs NormalWalkFSMs DoubleStanceFSMs UpStairsWalkFSMs DownStairsWalkFSMs UpSlopesWalkFSMs DownSlopesWalkFSMs SteppingStonesWalkFSMs)
