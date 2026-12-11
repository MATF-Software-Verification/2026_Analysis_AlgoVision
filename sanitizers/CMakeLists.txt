cmake_minimum_required(VERSION 3.16)
project(AlgoVisionSanitizers LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Test)

include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/core.cmake)

set(SANITIZER_FLAGS -fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
add_compile_options(${SANITIZER_FLAGS})
add_link_options(${SANITIZER_FLAGS})

add_library(algovision_core STATIC ${AV_CORE_SOURCES})
target_include_directories(algovision_core PUBLIC ${AV_CORE_INCLUDES})
target_link_libraries(algovision_core PUBLIC Qt6::Core)

add_library(algovision_core_unsigned STATIC ${AV_CORE_SOURCES})
target_compile_options(algovision_core_unsigned PRIVATE -fsanitize=unsigned-integer-overflow)
target_include_directories(algovision_core_unsigned PUBLIC ${AV_CORE_INCLUDES})
target_link_libraries(algovision_core_unsigned PUBLIC Qt6::Core)

file(GLOB TEST_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../unit_tests/tests/tst_*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/tst_*.cpp)
foreach(test_source ${TEST_SOURCES})
    get_filename_component(test_name ${test_source} NAME_WE)
    add_executable(${test_name} ${test_source})
    target_include_directories(${test_name} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../unit_tests/tests)
    if(test_name STREQUAL "tst_nodeidoverflow")
        target_link_libraries(${test_name} PRIVATE algovision_core_unsigned Qt6::Test)
    else()
        target_link_libraries(${test_name} PRIVATE algovision_core Qt6::Test)
    endif()
endforeach()
