cmake_minimum_required(VERSION 3.20)
project(Testing)


add_executable(Testing
        main.cpp
)

# Link to the backend library
target_link_libraries(Testing
        PRIVATE
        Lit
)
