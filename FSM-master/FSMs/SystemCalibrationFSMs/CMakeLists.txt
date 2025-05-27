include_directories(.)
include_directories(${FSM_BASE_DIR})

aux_source_directory(. DIR_SRCS_SYSTEM_CALIBRATIONFSMS)
add_library(SystemCalibrationFSMs ${DIR_SRCS_SYSTEM_CALIBRATIONFSMS})
#target_link_libraries(SystemCalibrationFSMs)
