cmake_minimum_required(VERSION 3.18)
project(DllInjectionTest)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

add_subdirectory(Injector)
add_subdirectory(GuessingGame)
add_subdirectory(Solver)
add_subdirectory(Hook)
