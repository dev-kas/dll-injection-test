cmake_minimum_required(VERSION 3.18)
project(GuessingGameSolver C)

set(CMAKE_C_COMPILER clang)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -O2")

add_executable(Solver main.c)
