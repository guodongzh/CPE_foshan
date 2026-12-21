#C编译器参数配置
add_compile_flags(BOTH -march=armv7r -mcpu=cortex-r5 -mfloat-abi=hard -mfpu=vfpv3-d16 -mlittle-endian -mthumb)

add_compile_flags(C -ffunction-sections -fdata-sections -fno-common -Wno-gnu-variable-sized-type-not-at-end)

# 根据编译工程的类型添加优化等级，并输出优化等级信息
if ("${CMAKE_BUILD_TYPE}" STREQUAL "Release")
    message(STATUS "Maximum optimization for speed")
    add_compile_flags(BOTH -Ofast)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "RelWithDebInfo")
    message(STATUS "Maximum optimization for speed, debug info included")
    add_compile_flags(BOTH -Ofast -g)
elseif ("${CMAKE_BUILD_TYPE}" STREQUAL "MinSizeRel")
    message(STATUS "Maximum optimization for size")
    add_compile_flags(BOTH -Os)
else ()
    message(STATUS "Minimal optimization, debug info included")
    add_compile_flags(BOTH -O0)
endif ()



