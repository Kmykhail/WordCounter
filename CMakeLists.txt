cmake_minimum_required(VERSION 3.20)
project(WordCounter)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_definitions(-DDEBUG)
else()
    remove_definitions(-DDEBUG)
endif()

option(ENABLE_PROFILING "Enable profiling with gprof" OFF)

if(ENABLE_PROFILING)
    add_compile_options(-pg)
    add_link_options(-pg)
endif()

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SRC_FILES
${CMAKE_SOURCE_DIR}/src/word_counter.cpp
${CMAKE_SOURCE_DIR}/src/file_manager.cpp
)

if(ENABLE_PROFILING)
    add_library(word_counter STATIC ${SRC_FILES})
else()
    add_library(word_counter SHARED ${SRC_FILES})
endif()

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(word_counter PRIVATE DEBUG)
endif()

install(TARGETS word_counter DESTINATION lib)

add_subdirectory(tests)
