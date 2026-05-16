cmake_minimum_required(VERSION 3.20)
project(Lit)

set(CMAKE_CXX_STANDARD 17)

set(HEADERS
    include/Library.h
    include/User.h
    include/OriginDate.h
    include/Literature.h
    include/Lit.h
    include/RecommenderSystem.h
)

set(SOURCES
    src/Library.cpp
    src/Literature.cpp
    src/OriginDate.cpp
    src/User.cpp
    src/RecommenderSystem.cpp
)

add_library(Lit
        STATIC
        ${HEADERS}
        ${SOURCES})

target_include_directories(Lit PUBLIC
        include/
)
