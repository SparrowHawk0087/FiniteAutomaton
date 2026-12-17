cmake_minimum_required(VERSION 3.16)
project(FiniteAutomaton LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(finite_automaton src/FiniteAutomaton.cpp)
target_include_directories(finite_automaton PUBLIC include)

add_executable(finite_automaton_demo src/main.cpp)
target_link_libraries(finite_automaton_demo PRIVATE finite_automaton)

enable_testing()
add_executable(finite_automaton_tests tests/FiniteAutomatonTests.cpp)
target_link_libraries(finite_automaton_tests PRIVATE finite_automaton)
add_test(NAME finite_automaton_tests COMMAND finite_automaton_tests)
