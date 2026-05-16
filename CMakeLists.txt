cmake_minimum_required(VERSION 3.20)
project(Itproject)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_subdirectory(backend)
# add_subdirectory(testing)
add_subdirectory(frontend)

configure_file(
    "${CMAKE_SOURCE_DIR}/parsed_batch.jsonl"
    "${CMAKE_CURRENT_BINARY_DIR}/parsed_batch.jsonl"
    COPYONLY
)

configure_file(
    "${CMAKE_SOURCE_DIR}/cache.json"
    "${CMAKE_CURRENT_BINARY_DIR}/cache.json"
    COPYONLY
)

#set_property(TARGET Testing PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
#set_property(TARGET Testing PROPERTY VS_DEBUGGER_COMMAND_ARGUMENTS "")
#set_property(DIRECTORY APPEND PROPERTY VS_STARTUP_PROJECT Testing)
