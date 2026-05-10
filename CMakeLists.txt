cmake_minimum_required(VERSION 3.20)
project(Itproject)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

add_subdirectory(backend)
add_subdirectory(testing)
#add_subdirectory(frontend)

set_property(TARGET Testing PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set_property(TARGET Testing PROPERTY VS_DEBUGGER_COMMAND_ARGUMENTS "")
set_property(DIRECTORY APPEND PROPERTY VS_STARTUP_PROJECT Testing)