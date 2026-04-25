cmake_minimum_required(VERSION 3.20)
project(Lit)

set(CMAKE_CXX_STANDARD 14)

set(HEADERS
    include/Library.h
    include/User.h
    include/OriginDate.h
    include/Literature.h
    include/Lit.h)

set(SOURCE
    src/Library.cpp
    src/Literature.cpp
    src/OriginDate.cpp)

add_library(Lit
        STATIC
        ${HEADERS}
        ${SOURCE})

target_include_directories(Lit PUBLIC
        include
)
