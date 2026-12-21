/**
 * @file    fault_injection_test.h
 * @brief   Core1故障留存单次自测接口
 * @author  LiuZhiJia
 * @date
 * @version 2.0
 *
 * @details 文件名为兼容现有CCS工程配置而保留。该模块只保留可选的单次
 *          Data Abort自测，不包含48小时循环、以太网或CAN联测逻辑。
 */
#ifndef FAULT_INJECTION_TEST_H
#define FAULT_INJECTION_TEST_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 交付版本默认关闭主动故障。验证时临时改为1U，上电30秒后Core1只触发一次；
 * 验证通过后必须恢复0U，避免产品运行过程中主动复位。
 */
#ifndef FAULT_RETENTION_SELF_TEST_ENABLE
#define FAULT_RETENTION_SELF_TEST_ENABLE          (0U)
#endif

#ifndef FAULT_RETENTION_SELF_TEST_DELAY_SECONDS
#define FAULT_RETENTION_SELF_TEST_DELAY_SECONDS   (30U)
#endif

#define FAULT_RETENTION_SELF_TEST_INVALID_ADDRESS (0xFFFFFFFCU)

/**
 * @brief Core1应用每秒调用一次的可选故障留存自测调度函数。
 * @retval 无。
 *
 * @note 宏关闭时为空操作；宏开启后到达设定时间仅触发一次Data Abort。
 */
void FaultRetentionSelfTest_run1s(void);

/**
 * @brief 在具名、禁止内联的函数内读取非法地址并触发Data Abort。
 * @retval 正常情况下不返回。
 *
 * @note 仅用于开发验证，正式交付必须保持FAULT_RETENTION_SELF_TEST_ENABLE=0U。
 */
void FaultRetentionSelfTest_triggerDataAbort(void);

#ifdef __cplusplus
}
#endif

#endif /* FAULT_INJECTION_TEST_H */
