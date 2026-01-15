include_directories(.)
include_directories(${FSM_BASE_DIR})
include_directories(..)

aux_source_directory(. DIR_SRCS_NORMAL_WALK_FSMS)
add_library(NormalWalkFSMs ${DIR_SRCS_NORMAL_WALK_FSMS})
target_link_libraries(NormalWalkFSMs stair_perception motor CSV2Eigen)
