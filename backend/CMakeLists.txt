cmake_minimum_required(VERSION 3.20)
project(Lit)

set(CMAKE_CXX_STANDARD 17)

set(HEADERS
    include/Library.h
    include/User.h
    include/OriginDate.h
    include/Literature.h
    include/Lit.h
)

set(SOURCES
    src/Library.cpp
    src/Literature.cpp
<<<<<<< HEAD
    src/OriginDate.cpp
)
=======
    src/OriginDate.cpp)
>>>>>>> 42f993680ff1f2dc3978263fa24b785ac9622616

add_library(Lit
        STATIC
        ${HEADERS}
        ${SOURCES})

target_include_directories(Lit PUBLIC
        include/
)