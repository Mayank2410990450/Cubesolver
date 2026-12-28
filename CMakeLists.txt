cmake_minimum_required(VERSION 3.16)
project(RubiksCubeSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rubiks_cube_solver
    main.cpp
    Model/RubiksCube.cpp
    PatternDatabases/NibbleArray.cpp
    PatternDatabases/math.cpp
    PatternDatabases/PatternDatabase.cpp
    PatternDatabases/CornerPatternDatabase.cpp
    PatternDatabases/CornerDBMaker.cpp
)

target_compile_options(rubiks_cube_solver PRIVATE -O2 -Wall -Wextra)
