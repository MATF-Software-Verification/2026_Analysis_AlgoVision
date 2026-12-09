cmake_minimum_required(VERSION 3.16)
project(AlgoVisionUnitTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Test)

include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/core.cmake)

# AlgoVision logic (graphs, algorithms, serialization) from the submodule, built once
add_library(algovision_core STATIC ${AV_CORE_SOURCES})
target_include_directories(algovision_core PUBLIC ${AV_CORE_INCLUDES})
target_link_libraries(algovision_core PUBLIC Qt6::Core)

enable_testing()

# one executable per test file: tests/tst_graph.cpp -> tst_graph
file(GLOB TEST_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/tests/tst_*.cpp)
foreach(test_source ${TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_link_libraries(${test_name} PRIVATE algovision_core Qt6::Test)
    add_test(NAME ${test_name} COMMAND ${test_name})
endforeach()
