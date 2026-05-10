cmake_minimum_required(VERSION 3.20)
project(Testing)

add_executable(${PROJECT_NAME}
        main.cpp
)

# Link to the backend library
target_link_libraries(${PROJECT_NAME}
        PRIVATE
        Lit
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../backend/include
)

# Для отладки в Visual Studio
set_property(TARGET ${PROJECT_NAME} PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
