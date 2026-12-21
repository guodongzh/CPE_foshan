/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       cfg_prase_app.h
 *@author     wenjunf
 *@date       2026.01.22
 *@brief      Core0 管理核 irigb_ip.cfg 配置解析应用接口。
 ******************************************************************************/
#ifndef _CFG_PRASE_APP_H
#define _CFG_PRASE_APP_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "can_const_define.h"
#include "cfg_text_parse.h"
#include "file_system.h"

#define CFG_IRIGB_STR_MAX_LEN   (32U)
#define CFG_IRIGB_INET_ADDR_LEN (16U)

#define STR_MAX_LEN             CFG_IRIGB_STR_MAX_LEN
#define INET_ADDRSTRLEN         CFG_IRIGB_INET_ADDR_LEN

#ifndef SWITCH_ON
#define SWITCH_ON               (0xAA)
#define SWITCH_OFF              (0x55)
#endif

/* IRIG-B 对时参数，由 Core0 解析 irigb_ip.cfg 后填写。 */
typedef struct
{
    uint32_t valid_flag;
    uint32_t Time_Mode;
    int32_t  Time_Zone;
    uint32_t B_Code_Check;
    uint32_t B_Code_Shake_us;
    uint32_t B_Code_Polarity;
    uint8_t  Sntp_Serve_IP[CFG_IRIGB_INET_ADDR_LEN];
} IRIGB_CFG_STRUCT;

/* 装置地址配置，用于默认组网地址和共享地址初始化。 */
typedef struct
{
    uint32_t valid_flag;
    uint32_t dev_addr;
} DEVICE_ADDR_CFG_STRUCT;

/* 单个核/网口的 IP 配置项。 */
typedef struct
{
    uint8_t core_num;
    uint8_t eth_num;
    uint8_t ip_addr[CFG_IRIGB_INET_ADDR_LEN];
} PORT_IP_CFG_STRUCT;

/* irigb_ip.cfg 中解析出的全部端口 IP 配置。 */
typedef struct
{
    uint32_t valid_flag;
    uint32_t set_ip_number;
    PORT_IP_CFG_STRUCT port_ip_cfg[64];
} PORT_IP_All_CFG_STRUCT;

/* irigb_ip.cfg 文件版本、平台和装置类型信息。 */
typedef struct
{
    uint32_t valid_flag;
    uint8_t  Plat_Type[CFG_IRIGB_STR_MAX_LEN];
    uint8_t  Dev_Type[CFG_IRIGB_STR_MAX_LEN];
    uint8_t  Cfg_Ver[CFG_IRIGB_STR_MAX_LEN];
} CFG_VERINFO_STRUCT;

/* Core0 管理核 irigb_ip.cfg 的完整解析结果。 */
typedef struct
{
    CFG_VERINFO_STRUCT     verinfo;
    IRIGB_CFG_STRUCT       irigb_cfg;
    DEVICE_ADDR_CFG_STRUCT device_addr_cfg;
    PORT_IP_All_CFG_STRUCT all_port_ip_cfg;
    uint32_t               cfg_file_checksum;
} IRIGB_IP_CFG_STRUCT;

/* 配置文件错误状态共享监视信息，由 Core0 配置解析和对时校验共同维护。 */
typedef struct _cfg_prase_Monitor_Inf_Struct
{
    uint32_t cfg_err_number;
    uint32_t cfg_err_location;
} cfg_prase_Monitor_Inf_Struct;

extern IRIGB_IP_CFG_STRUCT IRIGB_IP_Cfg;
extern cfg_prase_Monitor_Inf_Struct cfg_prase_Monitor_Inf;

/* Core0 读取并解析 irigb_ip.cfg 的主入口。 */
int32_t irigb_ip_cfg_read_main(void);

/* 以下接口由 irigb_ip_cfg_read_main() 按历史解析顺序内部调用。 */
int8_t read_irigb_ip_cfg_verinfo_cfg(void);
int8_t read_irigb_cfg(void);
int8_t read_device_addr_cfg(void);
int8_t read_port_ip_cfg(void);

/* 将点分十进制 IP 字符串转换为 4 字节数组，供 Core0 网络和 SNTP 配置使用。 */
int8_t ip_string_to_array(const uint8_t *ip_str, uint8_t *ip_array);

uint32_t cfg_prase_app_get_err_number(void);
uint8_t  cfg_prase_app_get_device_addr(uint8_t *dev_addr);
uint32_t cfg_prase_app_get_port_ip_number(void);
uint8_t  cfg_prase_app_get_port_ip_cfg(uint32_t index, uint8_t *core_num, uint8_t *eth_num, uint8_t ip_addr[CFG_IRIGB_INET_ADDR_LEN]);
uint8_t get_config_dev_addr(void);
#ifdef __cplusplus
}
#endif

#endif
