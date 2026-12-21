/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       setpoint_manager.h
 *@author     jinyangh
 *@date       2026.02.03
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2026.02.03  1.0       jinyangh    example
 ******************************************************************************/
#ifndef _SETPOINT_MANAGER_H
#define _SETPOINT_MANAGER_H

#ifdef __cplusplus
extern "C" 
{
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/
#include "platform.h"
#include "multiCoreEeprom.h"
/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/
#define SETPOINT_MAX_REGION_NUM        (8)    // 定值区个数
#define SETPOINT_TYPE_NUM_ASG          (512)  // 每个定值区4字节类型数据个数

#define SETTING_HEAD_FLAG_OK           (0x1A2B3C4D)
#define SETTING_REGION_FLAG_OK         (0xD4C3B2A1)

#define INFO_INIT_FLAG_OK              (0xA5)    // 初始化成功
#define INFO_INIT_FLAG_HEAD_ERR        (0xE1)    // 管理信息校验错误
#define INFO_INIT_FLAG_RUN_ERR         (0xE2)    // 运行区校验错误或标志位错误
#define INFO_INIT_FLAG_BAK_ERR         (0xE4)    // 备用区校验错误或标志位错误
#define INFO_INIT_FLAG_E2_RD_ERR       (0xE8)    // E2中读数据失败
#define INFO_INIT_FLAG_NULL            (0xA9)    // E2部分区域中无定值内容

#define OPERATION_ERR_INFO_NONE        (0x00)    // 未操作失败
#define OPERATION_ERR_INFO_PARAM       (0x01)    // A核下发数据错误
#define OPERATION_ERR_INFO_E2_WR       (0x02)    // E2写错误
#define OPERATION_ERR_INFO_CRC         (0x04)    // CRC校验错误
/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
typedef struct head
{
    uint32_t setting_head_flag;                           // 如果E2读出此值为SETTING_HEAD_FLAG_OK，则认为此E2已存有定值（R核底层自己处理）
                                                          // 不参与CRC校验
    uint32_t running_region_id;                           // 当前运行区ID
    uint32_t setpoint_head_crc;                           // 管理信息CRC校验
} setpoint_head; // 定值管理器头

typedef struct region
{
    uint32_t           setting_region_flag;              // 如果此值为SETTING_REGION_FLAG_OK，则认为此区域是E2的定值区（R核底层自己处理）
                                                         // 不参与CRC校验
    uint32_t           data_asg[SETPOINT_TYPE_NUM_ASG];  // 定值区数据
    uint32_t           region_crc;                       // 定值区的CRC校验
} setpoint_region; // 定值区

typedef struct ram
{
    uint32_t           operation_cnt;                    // A核操作次数（不写入E2，每次上电从0开始）
    uint32_t           region_id;                        // A核操作的定值区ID，如果是head，则为0xFF（不写入E2，要修改数时操作此变量）
    setpoint_head      head;
    setpoint_region    region[SETPOINT_MAX_REGION_NUM];
} setpoint_ram; // 定值内存映射区

typedef struct info
{
    uint32_t  init_flag;                               // 初始化标志，用于判断R核初始化状态（初始化阶段）
    uint32_t  region_num;                              // 有多少个定值区，有可能不同装置的定值区数可能不同
    uint32_t  region_crc_ok[SETPOINT_MAX_REGION_NUM];  // 定值区是否正常（正常为1，否则为0）
    uint32_t  running_region_id;                       // 当前运行区id
    uint32_t  operation_cnt;                           // 操作次数：不管对E2的操作是否成功，只要操作了计数都+1，一个区为一个整体+1，每次操作只能操作一个区（初始化为0）
    uint32_t  operation_err_cnt;                       // 用于记录R核累计操作失败的次数（非初始化阶段）（初始化为0）
    uint32_t  operation_err_info;                      // 用于记录R核最新一次操作失败的原因（非初始化阶段）（初始化为0）
} setpoint_info; // 定值反馈信息

typedef struct err_region_map
{
    uint32_t     err_region_id;                    // 用于表示当前E2写出错的区ID
    uint32_t     data_asg[SETPOINT_TYPE_NUM_ASG];  // 定值区数据
    uint32_t     region_crc;
    uint32_t     operation_cnt;                    // 操作次数
} setpoint_err_region_map; // E2写失败时对应定值区在E2中的实际数据
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
int32_t setpoint_init(void);
int32_t setpoint_scan(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* _SETPOINT_MANAGER_H */



/* 注意：
 * (1)A核类似于中转程序，只中转信息，不处理。
 * (2)运行定值功能的时候，E2中必须有定值数据，A核不会初始化下发定值数据，A核是在有定值数据的基础上运行。
 * (3)所以定值数据应该随着程序一起烧写到板卡，可以做成配置文件，或结合可视化固件下载时将定值数据一起下载到E2。
 * (4)不需要版本号，因为61850无版本概念，若想区分版本，可使用CRC校验码简单区分。
 * (5)如果A核下发的数据写失败，比如写10个数据，实际只写了5个数据，那么应该用setpoint_err_region_map将出问题的数据区从E2中读出（读出的数据中有5个是新的），
 *    要保证必须和E2中的实际数据保持一致，然后A核反馈给厂站失败信息，厂站可以重新查询，可人工修改。
 * (6)A核与R核之间采用同步交互机制，A核发送请求后，需等待R核响应完成，才能触发下一次操作，所以每次操作计数值只能+1。
 * */



/* 初始化：
 * R核：
 * (1)R核从E2中读出数据到ram，并设置ram.operation_cnt为0。
 * (2)R核校验head和每个region的CRC，如果都校验成功，则info.init_flag为OK。
 *    如果错误，则info.init_flag为错误标志。
 * (3)给info.region_num、info.running_region_id、info.region_crc_ok赋值，可以通过info.region_crc_ok来判断哪些区校验失败。
 * (4)info.operation_cnt+1。
 * (5)wb缓存：info区域、ram区域
 *
 * A核：
 * (1)inv缓存：info区域
 * (2)A核检测到info.operation_cnt=1，则说明R核初始化操作完成。
 * (3)判断info.init_flag，如果为OK或INFO_INIT_FLAG_BAK_ERR，则开始运行定值逻辑。
 *    如果info.init_flag为INFO_INIT_FLAG_BAK_ERR，还可以继续运行，只不过此时不能切换到校验失败的备用区。但是可以重新往错误的备用区写数据，成功后再切换。
 *    比如备用区2和3校验失败，那么就不能切换2或3区为运行区。但是可以重新往2和3区下值，成功后再切换。
 *    如果info.init_flag为其他值，则A核不能运行定值中转程序。
 * (4)inv缓存：ram区域
 * */

/* 运行态：修改值
 * A核：
 * (1)下发要修改的数据到region.data_asg，并且下发CRC校验。
 * (2)设置ram.region_id为要修改的区ID，并且ram.operation_cnt+1。
 * (3)wb缓存：ram区域
 * R核：
 * (1)inv缓存：ram区域
 * (2)判断ram.operation_cnt是否+1，如果是，则根据ram.region_id算备用区CRC。
 * (3)如果CRC失败，则info.operation_err_cnt+1，info.operation_err_info为CRC校验失败宏，并且最后info.operation_cnt+1。
 *    如果CRC通过，则写入E2，写成功则设置info.operation_err_info为NULL，info.operation_cnt+1。
 *    如果CRC通过，但写E2失败，则info.operation_err_cnt+1，info.operation_err_info为E2写失败宏，并且最后info.operation_cnt+1。
 *                         并且把当前操作的定值区数据读出到err_region_map（把备用区的数据读出来，因为只有写成功了备用区才会更新，备用区是一个一个数据的更新）。
 * (4)如果要修改的区ID的info.region_crc_ok为0（可能初始化读出的时候CRC校验错误），但修改区数据成功写入E2后，info.region_crc_ok会变为1，表示此处的区域变成正常状态。
 * (5)wb缓存：info区域（如果写失败，则还要wb缓存：err_region_map区域）
 * A核：
 * (1)inv缓存：info区域
 * (2)检测info.operation_cnt+1，并且info.operation_err_cnt未+1，info.operation_err_info为NULL，则操作成功。
 *    如果info.operation_cnt+1，info.operation_err_cnt+1，则操作失败，通过info.operation_err_info判断失败原因做下一步处理。
 * */

/* 运行态：切换区
 * A核：
 * (1)下发要切换的定值区id到head.running_region_id，并且下发CRC校验。不能切换到info.region_crc_ok为0的区域。
 * (2)设置ram.region_id为0xFF，并且ram.operation_cnt+1。
 * (3)wb缓存：ram区域
 * R核：
 * (1)inv缓存：ram区域
 * (2)判断ram.operation_cnt是否+1，如果是，则根据ram.region_id算head的CRC。
 * (3)如果CRC失败，则info.operation_err_cnt+1，info.operation_err_info为CRC校验失败宏，并且最后info.operation_cnt+1。
 *    如果CRC通过，则写E2，写成功后info.running_region_id为目标要切换的区域ID，info.operation_err_info为NULL，info.operation_cnt+1。
 *    如果CRC通过，但写E2失败，则info.operation_err_cnt+1，info.operation_err_info为E2写失败宏，并且最后info.operation_cnt+1。
 * (4)wb缓存：info区域
 * A核：
 * (1)inv缓存：info区域
 * (2)检测info.operation_cnt+1，并且info.operation_err_cnt未+1，info.operation_err_info为NULL，info.running_region_id为目的切换的区域ID，则操作成功。
 * */