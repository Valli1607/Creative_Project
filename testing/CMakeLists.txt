cmake_minimum_required(VERSION 3.20)
<<<<<<< HEAD
project(Testing)
=======
project(test)
>>>>>>> 42f993680ff1f2dc3978263fa24b785ac9622616


add_executable(Testing
        main.cpp
)

# Link to the backend library
target_link_libraries(Testing
        PRIVATE
        Lit
)
