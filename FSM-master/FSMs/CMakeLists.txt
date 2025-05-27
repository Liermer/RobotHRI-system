include_directories(InitializeState)
add_subdirectory(InitializeState)

include_directories(SystemCheckState)
add_subdirectory(SystemCheckState)

include_directories(SystemReadyState)
add_subdirectory(SystemReadyState)

include_directories(SystemFailedState)
add_subdirectory(SystemFailedState)

include_directories(DeviceLostState)
add_subdirectory(DeviceLostState)

include_directories(TrainningFSMs)
add_subdirectory(TrainningFSMs)

include_directories(EvaluationFSMs)
add_subdirectory(EvaluationFSMs)

include_directories(SystemCalibrationFSMs)
add_subdirectory(SystemCalibrationFSMs)

include_directories(${FSM_BASE_DIR})
include_directories(.)
aux_source_directory(. DIR_SRCS_FSMS)
add_library(FSMs ${DIR_SRCS_FSMS})

target_link_libraries(FSMs FSMBase)
target_link_libraries(FSMs InitializeState)
target_link_libraries(FSMs SystemCheckState)
target_link_libraries(FSMs SystemReadyState)
target_link_libraries(FSMs SystemFailedState)
target_link_libraries(FSMs DeviceLostState)
target_link_libraries(FSMs TrainningFSMs)
target_link_libraries(FSMs EvaluationFSMs)
target_link_libraries(FSMs SystemCalibrationFSMs)
