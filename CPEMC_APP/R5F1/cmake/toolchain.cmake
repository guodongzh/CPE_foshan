# 添加搜索工具链脚本
# 指定工具链(需要配置环境变量，cmake直接在环境变量里搜索)
message(STATUS "Checking toolchain ...")

if(NOT TOOLCHAIN)
    find_path(_TOOLCHAIN tiarmclang.exe)
    global_set(TOOLCHAIN "${_TOOLCHAIN}")
elseif(NOT "${TOOLCHAIN}" MATCHES "/$")
    global_set(TOOLCHAIN "${TOOLCHAIN}")
endif()

if(NOT TOOLCHAIN)
    message(FATAL_ERROR "TOOLCHAIN must be set, to absolute path of toolchain bin folder.")
endif()

message(STATUS "Using ${TOOLCHAIN} tiarmclang toolchain")

# 同时还需要配置make的环境变量，变编译时直接进入cmake输出目录命令行中输出make all执行编译
global_set(CMAKE_C_COMPILER tiarmclang)
global_set(CMAKE_CXX_COMPILER tiarmclang)
global_set(CMAKE_ASM_COMPILER tiarmclang)
global_set(CMAKE_AR tiarmar)
global_set(CMAKE_LINKER tiarmlnk)
global_set(CMAKE_OBJCOPY tiarmobjcopy)
