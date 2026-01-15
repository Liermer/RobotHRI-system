include_directories(.)
include_directories(${FSM_BASE_DIR})
include_directories(..)

find_package(Eigen3 REQUIRED)
include_directories(${EIGEN3_INCLUDE_DIR})

aux_source_directory(. DIR_SRCS_CSV2EIGEN)
add_library(CSV2Eigen ${DIR_SRCS_CSV2EIGEN})
# target_link_libraries(CSV2Eigen)
