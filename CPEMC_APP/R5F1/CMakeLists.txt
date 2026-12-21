cmake_minimum_required(VERSION 3.22)
set(CMAKE_SYSTEM_NAME Generic)

# 添加一些自定义的宏命令
include(./cmake/macros.cmake)

# 指定工具链
include(./cmake/toolchain.cmake)

#添加编译器参数
include(./cmake/compile-flags.cmake)

# 指定编译的库类型
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# 导出编译编译命令json文件
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 工程设置
project(CPEMC_2A_R1_debug_SMT C ASM)

set(MCU_PLUS_SDK_PATH C:/ti/mcu_plus_sdk_am64x_08_06_00_45)

header_directories(app)
header_directories(app/app_common_prog)
header_directories(app/app_DIO_prog)
header_directories(app/app_mu_prog)
header_directories(app/app_mu_prog/app_FT3_src_prog)
header_directories(app/app_mu_prog/app_SV_prog)
header_directories(app/app_mu_prog/app_AD_src_prog)
header_directories(app/app_relay_mms_prog)
header_directories(app/app_st_prog)
header_directories(app/app_tools_prog)
header_directories(app/ccd_cfg_file_prog)
header_directories(app/hard_drv_prog)

header_directories(../../CPEMC_2A/common)
include_directories(../../CPEMC_2A/)
include_directories(../../CPEMC_2A/common)
include_directories(../../CPEMC_2A/common/board)
include_directories(../../CPEMC_2A/common/bsp/include)
include_directories(../../CPEMC_2A/common/drivers)
include_directories(../../CPEMC_2A/common/kernel)

header_directories(../../CPEMC_2A/optional_lib/DIO_lib_prog/)
header_directories(../../CPEMC_2A/optional_lib/PSCode_lib_prog)
header_directories(../../CPEMC_2A/optional_lib/PlatformCommIntf_lib)
header_directories(../../CPEMC_2A/optional_lib/SpecialFWLib)

include_directories(../../CPEMC_2A/optional_lib)
include_directories(../../CPEMC_2A/optional_lib/DIO_lib_prog/include)
include_directories(../../CPEMC_2A/optional_lib/PlatformCommIntf_lib/include)
include_directories(../../CPEMC_2A/optional_lib/PSCode_lib_prog)
include_directories(../../CPEMC_2A/optional_lib/SpecialFWLib/include)


include_directories(../../CPEMC_2A/common/middleware/)
include_directories(../../CPEMC_2A/common/middleware/interrupt/include)
include_directories(../../CPEMC_2A/common/middleware/analog_data_samp/include)
include_directories(../../CPEMC_2A/common/middleware/can_ipc/include)
include_directories(../../CPEMC_2A/common/middleware/enet_ipc/include)
include_directories(../../CPEMC_2A/common/middleware/file_system/include)
include_directories(../../CPEMC_2A/common/middleware/ipc_common/include)
include_directories(../../CPEMC_2A/common/middleware/led/include)
include_directories(../../CPEMC_2A/common/middleware/net_protocol_prog/include)
include_directories(../../CPEMC_2A/common/middleware/pcie/include)
include_directories(../../CPEMC_2A/common/middleware/report_manage/include)
include_directories(../../CPEMC_2A/common/middleware/wdg_monitor/include)

include_directories(.)

# 添加编译器预处理宏
add_compile_definitions(SOC_AM64X _DEBUG_=1 CORE_R5F1 CPU_PLATFORM_TI6442 SPI_CFG_EN DRV_TEST_MODE=0 MU_FUNC SMARTDEV_FUNC Aurora_RTDS_FUNC_RUN)

#添加链接器参数
file(GLOB LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/*.lds ${CMAKE_SOURCE_DIR}/*.cmd)
include(./cmake/linker-flag.cmake)

#使用正则表达式递归搜索文件，保存到 SRCS 变量中
file(GLOB_RECURSE SRCS
        "app/*.c" "app/*.h" "debug_config.h"
        "../../CPEMC_2A/empty_CPEMC_2A.c"
        "../../CPEMC_2A/common/board/*.c" 
        "../../CPEMC_2A/common/bsp/*.c" 
        "../../CPEMC_2A/common/drivers/*.c" 
        "../../CPEMC_2A/common/kernel/*.c" 
        "../../CPEMC_2A/common/middleware/*.c" 
        "../../CPEMC_2A/optional_lib/DIO_lib_prog/*.c"
        "../../CPEMC_2A/optional_lib/Time_Sync_lib_prog/*.c"
        "../../CPEMC_2A/optional_lib/PlatformCommIntf_lib/*.c"
        "../../CPEMC_2A/optional_lib/PSCode_lib_prog/*.c"
        "../../CPEMC_2A/optional_lib/SpecialFWLib/src/adx_data.c"
        "../../CPEMC_2A/optional_lib/SpecialFWLib/src/g_eth_data.c"
        "../../CPEMC_2A/optional_lib/SpecialFWLib/src/statcom.c"
        "../../CPEMC_2A/optional_lib/SpecialFWLib/src/ipc_scada_data.c"
        "../../CPEMC_2A/optional_lib/SpecialFWLib/src/ipc_scada_rpmsg.c"
        )
#以SRCS源文件添加构建目标
add_executable(${PROJECT_NAME}.out main.c ${SRCS} ${LINKER_SCRIPT})

add_custom_target(build ALL
        COMMAND cd Debug
        COMMAND make all -j32
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "build ccs project"
)
