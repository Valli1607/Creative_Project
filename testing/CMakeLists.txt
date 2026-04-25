cmake_minimum_required(VERSION 3.20)
project(test)

add_executable(${PROJECT_NAME}
        main.cpp
)

# Link to the backend library
target_link_libraries(${PROJECT_NAME}
        PRIVATE
        Lit
)
