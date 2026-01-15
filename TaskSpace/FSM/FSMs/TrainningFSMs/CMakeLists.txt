include_directories(.)
include_directories(${FSM_BASE_DIR})

include_directories(SeatedFSMs)
add_subdirectory(SeatedFSMs)

include_directories(StandingUpState)
add_subdirectory(StandingUpState)

include_directories(SittingDownState)
add_subdirectory(SittingDownState)

include_directories(StandingFSMs)
add_subdirectory(StandingFSMs)

include_directories(WalkFSMs)
add_subdirectory(WalkFSMs)

include_directories(CSV2Eigen)
add_subdirectory(CSV2Eigen)

aux_source_directory(. DIR_SRCS_TRAINNING_FSMS)
add_library(TrainningFSMs ${DIR_SRCS_TRAINNING_FSMS})
target_link_libraries(TrainningFSMs SeatedFSMs StandingUpState SittingDownState StandingFSMs WalkFSMs CSV2Eigen)
