include_directories(.)
include_directories(..)
include_directories(${FSM_BASE_DIR})

include_directories(SeatedKeepFSMs)
add_subdirectory(SeatedKeepFSMs)

aux_source_directory(. DIR_SRCS_SEATED_FSMS)
add_library(SeatedFSMs ${DIR_SRCS_SEATED_FSMS})
target_link_libraries(SeatedFSMs SeatedKeepFSMs)
