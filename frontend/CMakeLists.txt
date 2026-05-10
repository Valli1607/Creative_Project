cmake_minimum_required(VERSION 3.20)
project(ITproject_Frontend)

add_executable(${PROJECT_NAME}
    main.cpp
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Widgets
    Lit
)

target_include_directories(Frontend PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../backend/include
)