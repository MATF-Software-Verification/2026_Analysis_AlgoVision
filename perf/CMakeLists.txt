cmake_minimum_required(VERSION 3.16)
project(AlgoVisionPerf LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/core.cmake)

add_compile_options(-fno-omit-frame-pointer)

add_library(algovision_core STATIC ${AV_CORE_SOURCES})
target_include_directories(algovision_core PUBLIC ${AV_CORE_INCLUDES})
target_link_libraries(algovision_core PUBLIC Qt6::Core)

add_executable(profile_algorithms ${CMAKE_CURRENT_SOURCE_DIR}/../callgrind/profile_algorithms.cpp)
target_link_libraries(profile_algorithms PRIVATE algovision_core)
