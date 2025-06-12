include_directories(.)


aux_source_directory(${OS_DIR} DIR_SRCS_OS)
add_library(OS ${DIR_SRCS_OS})
target_link_libraries(OS)