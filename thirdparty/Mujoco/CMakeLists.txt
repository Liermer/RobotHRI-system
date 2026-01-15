# 设置 CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 查找 MuJoCo 头文件目录
find_path(MUJOCO_INCLUDE_DIR
    NAMES mujoco.h
    PATHS ${CMAKE_CURRENT_SOURCE_DIR}/mujoco/include
    NO_DEFAULT_PATH
)

# 查找 MuJoCo 库文件
find_library(MUJOCO_LIBRARY
    NAMES mujoco
    PATHS ${CMAKE_CURRENT_SOURCE_DIR}/mujoco/lib
    NO_DEFAULT_PATH
)

# 检查是否找到 MuJoCo 头文件和库文件
if(MUJOCO_INCLUDE_DIR AND MUJOCO_LIBRARY)
    set(MUJOCO_FOUND TRUE)
    message(STATUS "Found MuJoCo: ${MUJOCO_LIBRARY}")
else()
    set(MUJOCO_FOUND FALSE)
    message(STATUS "Could not find MuJoCo library")
endif()

# 提供包含目录和链接库的接口
add_library(Mujoco INTERFACE)
target_include_directories(Mujoco INTERFACE ${MUJOCO_INCLUDE_DIR})
target_link_libraries(Mujoco INTERFACE ${MUJOCO_LIBRARY})
