include_directories(.)
include_directories(${FSM_BASE_DIR})
include_directories(..)

# include_directories(${PROJECT_SOURCE_DIR}/mujoco_RGBD/src)

aux_source_directory(. DIR_SRCS_DOUBLE_STANCE_FSMS)
add_library(DoubleStanceFSMs ${DIR_SRCS_DOUBLE_STANCE_FSMS})
target_link_libraries(DoubleStanceFSMs stair_perception motor CSV2Eigen)
