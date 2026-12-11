cmake_minimum_required(VERSION 3.16)
project(AlgoVisionFuzzing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/core.cmake)

add_compile_options(-fsanitize=fuzzer-no-link,address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer)
add_link_options(-fsanitize=address,undefined)

add_library(algovision_core STATIC ${AV_CORE_SOURCES})
target_include_directories(algovision_core PUBLIC ${AV_CORE_INCLUDES})
target_link_libraries(algovision_core PUBLIC Qt6::Core)

file(GLOB TARGET_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/targets/fuzz_*.cpp)
foreach(target_source ${TARGET_SOURCES})
    get_filename_component(target_name ${target_source} NAME_WE)
    add_executable(${target_name} ${target_source})
    target_compile_options(${target_name} PRIVATE -fsanitize=fuzzer)
    target_link_options(${target_name} PRIVATE -fsanitize=fuzzer)
    target_link_libraries(${target_name} PRIVATE algovision_core)
endforeach()
