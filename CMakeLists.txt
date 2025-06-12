project(RobotHRI)
cmake_minimum_required(VERSION 2.8 FATAL_ERROR)
# cmake_minimum_required(VERSION 3.10...3.22)

# SET(CMAKE_BUILD_TYPE "Debug")
# SET(CMAKE_CXX_FLAGS_DEBUG "$ENV{CXXFLAGS} -O0 -Wall -g2 -ggdb -fPIC -lpthread")
# SET(CMAKE_CXX_FLAGS_RELEASE "$ENV{CXXFLAGS} -O0 -Wall -fPIC")
# set(CMAKE_SYSTEM_NAME Linux)
# SET(CMAKE_SYSTEM_PROCESSOR arm)

# set(CMAKE_C_COMPILER_WORKS TRUE)
# SET(CMAKE_CXX_COMPILER_WORKS TRUE)
# SET(TOOLCHAIN_DIR "/home/zxh/tool/esm6800/sysroots/x86_64-pokysdk-linux/usr/bin/arm-emtronix-linux-gnueabi")
# SET(CMAKE_C_COMPILER ${TOOLCHAIN_DIR}/arm-emtronix-linux-gnueabi-gcc)
# SET(CMAKE_CXX_COMPILER ${TOOLCHAIN_DIR}/arm-emtronix-linux-gnueabi-g++)


SET(OS_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/OS)
SET(FSM_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/FSM)
SET(TASKS_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/Tasks)
SET(TASK_TCP_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/Tasks/TaskTCP)


include_directories(TaskSpace/OS)
add_subdirectory(TaskSpace/OS)

include_directories(TaskSpace/Tasks)
add_subdirectory(TaskSpace/Tasks)

include_directories(TaskSpace/FSM)
add_subdirectory(TaskSpace/FSM)

aux_source_directory(InteractiveSpace DIR_SRCS_MAIN)

add_executable(robotHRI ${DIR_SRCS_MAIN})
target_link_libraries(robotHRI OS Tasks FSM)


