project(RobotHRI)
# cmake_minimum_required(VERSION 2.8 FATAL_ERROR)
cmake_minimum_required(VERSION 3.10)

# set(CMAKE_CXX_STANDARD 11)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# 强制用 C++17 标准编译
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # 禁用编译器特有扩展（比如GNU的非标准语法）

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O3")

SET(OS_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/OS)
SET(FSM_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/FSM)
SET(TASKS_DIR ${PROJECT_SOURCE_DIR}/TaskSpace/Tasks)
SET(MUJOCO_RGBD ${PROJECT_SOURCE_DIR}/mujoco_RGBD)

include_directories(TaskSpace/OS)
add_subdirectory(TaskSpace/OS)
include_directories(TaskSpace/Tasks)
add_subdirectory(TaskSpace/Tasks)
include_directories(TaskSpace/FSM)
add_subdirectory(TaskSpace/FSM)
include_directories(${MUJOCO_RGBD}/include)
add_subdirectory(${MUJOCO_RGBD})
add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/)

link_directories(${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/mujoco/lib)

# aux_source_directory(InteractiveSpace DIR_SRCS_MAIN)

# add_executable(robotHRI ${DIR_SRCS_MAIN})
add_executable(robotHRI InteractiveSpace/main.cpp)
target_link_libraries(robotHRI FSM stair_perception pthread OS Tasks dl m GL glfw ${OPENGL_LIBRARIES} ${GLFW_LIBRARIES} ${PCL_LIBRARIES})


