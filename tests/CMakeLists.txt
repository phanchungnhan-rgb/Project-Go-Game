cmake_minimum_required(VERSION 3.20)
project(NoGoNoLifeTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(go_test_suite
    go_test_suite.cpp
    ../engine/engine.cpp
    ../engine/handler.cpp
    ../engine/MCTSRandomAI.cpp
    ../engine/MinimaxAI.cpp
    ../debug/log.cpp
)

target_include_directories(go_test_suite PRIVATE ..)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(go_test_suite PRIVATE -Wno-write-strings)
endif()
