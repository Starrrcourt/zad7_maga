cmake_minimum_required(VERSION 3.10)
project(ParallelCountingSort CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_BUILD_TYPE Release)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-pthread)
endif()


if(MSVC)
    add_compile_options(/MP)  
    add_compile_options(/O2)  
endif()

add_executable(CountingSortDemo CountingSortWithParallel.cpp
    CountingSorter.cpp
    ParallelCountingSorter.cpp)

target_include_directories(CountingSortDemo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

find_package(Threads REQUIRED)
target_link_libraries(CountingSortDemo PRIVATE Threads::Threads)

add_executable(SimpleTest
    CountingSorter.cpp
    CountingSorter.h
    Sorter.h)

target_sources(SimpleTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/simple_test.cpp)
target_include_directories(SimpleTest PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(SimpleTest PRIVATE Threads::Threads)

message(STATUS "Для SimpleTest создайте файл simple_test.cpp с тестами")