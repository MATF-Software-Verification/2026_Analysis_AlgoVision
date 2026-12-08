set(AV_ROOT ${CMAKE_CURRENT_LIST_DIR}/../AlgoVision/AlgoVision)
file(GLOB AV_CORE_SOURCES
    ${AV_ROOT}/Source/Graph/*.cpp
    ${AV_ROOT}/Source/Algorithm/*.cpp
    ${AV_ROOT}/Source/Serialization/*.cpp)
set(AV_CORE_INCLUDES
    ${AV_ROOT}/Headers ${AV_ROOT}/Headers/Graph
    ${AV_ROOT}/Headers/Algorithm ${AV_ROOT}/Headers/Serialization)
