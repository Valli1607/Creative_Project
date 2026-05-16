cmake_minimum_required(VERSION 3.20)
project(ITproject_Frontend)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(${PROJECT_NAME}
    main.cpp
    mainwindow.h mainwindow.cpp
    homepage.h homepage.cpp
    searchpage.h searchpage.cpp
    userpage.h userpage.cpp
    settingspage.h settingspage.cpp
    bookcard.h bookcard.cpp
    bookpage.h bookpage.cpp
    bookarea.h bookarea.cpp
    getCover.h
    toQStringList.h
    flowlayout.h flowlayout.cpp
)

target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)
target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)
target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)
target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)
target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)
target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)
target_link_libraries(ITproject_Frontend PRIVATE Qt6::Widgets)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    Qt6::Widgets
    Lit
)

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

target_include_directories(ITproject_Frontend PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../backend/include
)
