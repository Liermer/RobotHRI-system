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


## Make sure MuJoCo and PCL include dirs are available before adding subprojects
include_directories(${MUJOCO_RGBD}/include)
include_directories(${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/mujoco/include)
link_directories(${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/mujoco/lib)

# Try to find PCL globally so headers like <pcl/io/pcd_io.h> are available to all subprojects
find_package(PCL QUIET COMPONENTS common io visualization filters features segmentation surface sample_consensus search kdtree octree)
if(PCL_FOUND)
	message(STATUS "Top-level: Found PCL, adding include dirs")
	include_directories(${PCL_INCLUDE_DIRS})
	add_definitions(${PCL_DEFINITIONS})
else()
	message(WARNING "Top-level: PCL not found globally. Some modules may fail to compile if they depend on PCL.")
endif()

add_subdirectory(${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/)

include_directories(TaskSpace/OS)
add_subdirectory(TaskSpace/OS)
include_directories(TaskSpace/Tasks)
add_subdirectory(TaskSpace/Tasks)
include_directories(TaskSpace/FSM)
add_subdirectory(TaskSpace/FSM)
add_subdirectory(${MUJOCO_RGBD})

# Try to locate MuJoCo library in the expected thirdparty location
find_library(MUJOCO_LIB NAMES mujoco mujoco200
			 HINTS ${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/mujoco/lib)
if(MUJOCO_LIB)
	message(STATUS "Found MuJoCo library: ${MUJOCO_LIB}")
else()
	message(WARNING "MuJoCo library not found in ${CMAKE_SOURCE_DIR}/thirdparty/Mujoco/mujoco/lib — MuJoCo-related features will be disabled or may fail to link")
endif()

# aux_source_directory(InteractiveSpace DIR_SRCS_MAIN)

# add_executable(robotHRI ${DIR_SRCS_MAIN})
## Make ExecutiveSpace available (provides `motor` library and headers)
add_subdirectory(${CMAKE_SOURCE_DIR}/ExecutiveSpace)

find_package(Threads REQUIRED)

add_executable(robotHRI InteractiveSpace/main.cpp)
target_link_libraries(robotHRI
		PRIVATE
			FSM
			stair_perception
			ExecutiveSpace::motor
			OS
			Tasks
			dl
			m
			GL
			glfw
			${OPENGL_LIBRARIES}
			${GLFW_LIBRARIES}
			${PCL_LIBRARIES}
			Threads::Threads
)

# If we found MuJoCo above, link it into the executable
if(MUJOCO_LIB)
    target_link_libraries(robotHRI PRIVATE ${MUJOCO_LIB})
endif()


