add_subdirectory(TaskFSMs)

# file(GLOB SOURCES "*.cpp")

include_directories(.)
include_directories(${OS_DIR})
include_directories(TaskFSMs)

aux_source_directory(. DIR_SRCS_TASKS)
aux_source_directory(${OS_DIR} DIR_SRCS_TASKS)

add_library(Tasks ${DIR_SRCS_TASKS})
target_link_libraries(Tasks TaskFSMs)
