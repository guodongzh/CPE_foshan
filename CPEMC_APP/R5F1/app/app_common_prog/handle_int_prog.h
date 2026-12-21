#ifndef __HANDLE_INT_PROG_H_
#define __HANDLE_INT_PROG_H_ 1

#ifdef CPU_PLATFORM_TI829

#define HARD_INT_PERIOD_US 500  // 硬中断周期us数
#define SOFT_INT_PERIOD_US 500  // 软中断周期us数
#else
#define HARD_INT_PERIOD_US (g_share_samp_runtime_cfg.hard_int_period_us)  // 硬中断周期
#endif

extern sys_samp_info_t     g_sys_samp_info;
extern SHARE_SAMP_RUNTIME_CFG_STRUCT g_share_samp_runtime_cfg;
#define SVPUB_SAMP_RATE_PERIOD_MAX 256U // 当前采样环形缓存最大支持256点/周波

#if defined(CPU_PLATFORM_TI829) || defined(WINNT)
#define SYSTEM_FRE_HZ          50U  // TI829和Windows仿真保持原有固定参数
#define FETH_SVPUB_SAMP_RATE_PERIOD 80U
#else
#define SYSTEM_FRE_HZ          (g_share_samp_runtime_cfg.system_freq_hz)  // 系统频率
#define SAMP_RATED_DOT_1SEC    (g_sys_samp_info.samp_rate_1sec_hz)  // 1秒采样率：就对应采样核R1的硬中断频率
#define SVPUB_SAMP_POINT_US    HARD_INT_PERIOD_US                         // 采样间隔us数
#define FETH_SVPUB_SAMP_RATE_PERIOD (g_share_samp_runtime_cfg.feth_points_per_cycle) // 百兆SV每周波采样点数
#endif
#if defined(CPU_PLATFORM_TI829) || defined(WINNT)
#define SAMP_RATED_DOT_1SEC    (g_sys_samp_info.samp_rate_1sec_hz)
#define SVPUB_SAMP_POINT_US    HARD_INT_PERIOD_US
#endif
#if defined(CPU_PLATFORM_TI6442)
#define FPGA_SAMP_RATED_PERIOD (g_share_samp_runtime_cfg.fpga_points_per_cycle)  // FPGA一个周波AD采样点数
#endif

// 时钟定义
// 插值使用
#define FPGA_CLK_TIME_1S (FPGA_FREQ_MHZ * 1000000)  // FPGA的1秒时钟

void handle_hard_int_prog(void *arg);
void handle_soft_int_prog(void *arg);
void handle_int_1ms_DI_slot_prog(void);

#endif