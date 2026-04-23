cmake_minimum_required(VERSION 4.2)
project(.)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(ITproject
        Literature.h
        main.cpp
        User.h
        Literature.cpp
        OriginDate.cpp
        OriginDate.h)
