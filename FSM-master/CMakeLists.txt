project(FSM)
cmake_minimum_required(VERSION 2.8 FATAL_ERROR) 
SET(CMAKE_BUILD_TYPE "Release")  
SET(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -O0 -Wall -g2 -ggdb -fPIC")  
SET(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -O3 -Wall -fPIC")  

include_directories(${FSM_BASE_DIR})
add_subdirectory(${FSM_BASE_DIR})

include_directories(${FSM_DIR}/FSMs)
add_subdirectory(${FSM_DIR}/FSMs)

aux_source_directory(${FSM_DIR} DIR_SRCS_MAIN)

add_executable(fsm_test ${DIR_SRCS_MAIN})
target_link_libraries(fsm_test FSMBase FSMs)
