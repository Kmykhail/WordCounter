cmake_minimum_required(VERSION 3.20)
project(WordCounterTests)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build." FORCE)
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG)
endif()

include_directories(${CMAKE_SOURCE_DIR}/include ${CMAKE_SOURCE_DIR}/tests)
set(TEST_SRC_FILES
    ${CMAKE_SOURCE_DIR}/tests/basic_test.cpp
)

add_executable(word_counter_tests ${TEST_SRC_FILES})

target_link_libraries(word_counter_tests word_counter)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")                                                                                                   
    target_compile_definitions(word_counter_tests PRIVATE DEBUG)                                                                        
endif()

if(ENABLE_PROFILING)
    target_compile_options(word_counter_tests PRIVATE -pg)
    target_link_options(word_counter_tests PRIVATE -pg)
    target_compile_definitions(word_counter_tests PRIVATE PROFILING)
endif()
