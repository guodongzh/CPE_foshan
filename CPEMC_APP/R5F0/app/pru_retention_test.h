/**
 * @file    pru_retention_test.h
 * @brief   R5异常现场热复位留存初始化接口
 * @author  LiuZhiJia
 * @date
 * @version 2.1
 *
 * @details 文件名为兼容现有CCS工程配置而保留。正式路径仅由Core0配置
 *          PRU_ICSSG0复位隔离、读取Core0~Core3故障记录并由R5直接预置ACK；
 *          不装载、不启动PRU0固件。
 */
#ifndef PRU_RETENTION_TEST_H
#define PRU_RETENTION_TEST_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 初始化R5异常现场热复位留存功能。
 * @retval 无。
 *
 * @note 只能在Core0正常启动上下文、DebugP串口和Sciclient已初始化后调用；
 *       禁止在ISR或同步异常处理函数中调用。
 */
void FaultRetention_init(void);

#ifdef __cplusplus
}
#endif

#endif /* PRU_RETENTION_TEST_H */
