/******************************************************************************
 *@copyright  Copyright(c) 2024 RXHK.Co.,Ltd.
 *@file       net_storm_filter_cfg.h
 *@author     wenjunf
 *@date       2025.12.23
 *@brief
 *@par        History
 *Date        Version   Author     Description
 *2025.12.23  1.0       wenjunf    example
 ******************************************************************************/
#ifndef __NET_STORM_FILTER_CFG_H__
#define __NET_STORM_FILTER_CFG_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*/
/*                           Include Files                                   */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of constants                              */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                      Definition of datatype                               */
/*---------------------------------------------------------------------------*/
/* ============================================================
 *  基础 bitfield 定义
 * ============================================================ */
/* ---------- Func_Sel_Filter : 16bit ---------- */
typedef struct {
    uint16_t goose_filter_en : 1;   /* Bit0 */
    uint16_t sv_filter_en    : 1;   /* Bit1 */
    uint16_t mms_filter_en   : 1;   /* Bit2 */
    uint16_t other_filter_en : 1;   /* Bit3 */
    uint16_t mac_check_en    : 1;   /* Bit4 */
    uint16_t crc_filter_en   : 1;   /* Bit5 */
    uint16_t reserved        : 9;   /* Bit6~Bit14 */
    uint16_t all_filter_en   : 1;   /* Bit15 */
} func_sel_filter_bits_t;

typedef union {
    uint16_t value;
    func_sel_filter_bits_t bits;
} func_sel_filter_u;


/* ---------- FlowCtrlEn : 32bit ---------- */
typedef struct {
    uint32_t goose_flow_en : 1;   /* Bit0 */
    uint32_t sv_flow_en    : 1;   /* Bit1 */
    uint32_t mms_flow_en   : 1;   /* Bit2 */
    uint32_t bc_mc_flow_en : 1;   /* Bit3 */
    uint32_t uc_flow_en    : 1;   /* Bit4 */
    uint32_t reserved      : 27;  /* Bit5~31 */
} flow_ctrl_en_bits_t;

typedef union {
    uint32_t value;
    flow_ctrl_en_bits_t bits;
} flow_ctrl_en_u;


/* ---------- Eth_port : 32bit / 每2bit一个端口 ---------- */
typedef struct {
    uint32_t port0  : 2;
    uint32_t port1  : 2;
    uint32_t port2  : 2;
    uint32_t port3  : 2;
    uint32_t port4  : 2;
    uint32_t port5  : 2;
    uint32_t port6  : 2;
    uint32_t port7  : 2;
    uint32_t port8  : 2;
    uint32_t port9  : 2;
    uint32_t port10 : 2;
    uint32_t port11 : 2;
    uint32_t port12 : 2;
    uint32_t port13 : 2;
    uint32_t port14 : 2;
    uint32_t port15 : 2;
} eth_port_bits_t;

typedef union {
    uint32_t value;
    eth_port_bits_t bits;
} eth_port_u;

/* ============================================================
 *  子表结构定义
 * ============================================================ */

/* ---------- Goose / SV APPID 表项 ---------- */
#pragma pack(push, 1)
typedef struct {
    eth_port_u eth_port;   /* 32bit */
    uint16_t   appid;      /* APPID */
    uint32_t   reserved;
} appid_entry_t;
#pragma pack(pop)


/* ---------- MMS MAC 表项 ---------- */
#pragma pack(push, 1)
typedef struct {
    eth_port_u eth_port;   /* 32bit */
    uint8_t   mac[6];       /* MAC Byte1~6 */
} mac_entry_t;
#pragma pack(pop)


/* ---------- other 表项 ---------- */
#pragma pack(push, 1)
typedef struct {
    uint16_t   Ethnet_Type;
    uint8_t    reserved[8];
} other_entry_t;
#pragma pack(pop)

/* ============================================================
 *  网络风暴抑制完整配置结构体（PCIe 0x7000）
 * ============================================================ */
#pragma pack(push, 1)
typedef struct _spi_net_storm_filter_cfg_t
{
    /* 0x000 */
    flow_ctrl_en_u      flow_ctrl_en;         /* 0x004 */

    uint16_t            goose_flow_period;
    uint16_t            goose_flow_num;

    uint16_t            sv_flow_period;
    uint16_t            sv_flow_num;

    uint16_t            mms_flow_period;
    uint16_t            mms_flow_num;

    uint16_t            bc_mc_flow_period;
    uint16_t            bc_mc_flow_num;

    uint16_t            uc_flow_period;
    uint16_t            uc_flow_num;

    /* 0x018 */
    func_sel_filter_u   func_sel_filter;      /* 0x002 */

    uint16_t            goose_eth_type;       /* 0x88B8 */
    uint16_t            sv_eth_type;          /* 0x88BA */
    uint16_t            mms_eth_type;         /* 0x0800 */
    uint8_t             goose_appid_num;      /* 0~24   */
    uint8_t             sv_appid_num;         /* 0~4    */
    uint8_t             mac_addr_num;         /* 0~4    */
    uint8_t             other_type_num;       /* 0~8    */

    /* 0x024 */
    appid_entry_t       goose_table[24];      /* 0x0F0 */

    /* 0x114 */
    appid_entry_t       sv_table[4];          /* 0x028 */

    /* 0x13c */
    mac_entry_t         mms_table[4];         /* 0x028 */

    /* 0x164 */
    other_entry_t       other_eth_type[8];    /* 0x050 */
} spi_net_storm_filter_cfg_t;

#pragma pack(pop)


/* ============================================================
 *  编译期尺寸校验
 * ============================================================ */
_Static_assert(sizeof(func_sel_filter_u) == 2, "func_sel_filter_u size error");
_Static_assert(sizeof(flow_ctrl_en_u)   == 4, "flow_ctrl_en_u size error");
_Static_assert(sizeof(eth_port_u)       == 4, "eth_port_u size error");
_Static_assert(sizeof(spi_net_storm_filter_cfg_t) == 436,
               "net_storm_filter_cfg_t size mismatch");
/*---------------------------------------------------------------------------*/
/*                      Definition of interface                              */
/*---------------------------------------------------------------------------*/
// spi配置接口
extern spi_net_storm_filter_cfg_t spi_net_storm_filter_cfg;
extern spi_net_storm_filter_cfg_t spi_net_storm_filter_cfg_bak;

// func definition
int32_t spi_cfg_net_storm_filter(spi_net_storm_filter_cfg_t *cfg, spi_net_storm_filter_cfg_t *cfg_bak);
void spi_net_storm_cfg_init_default(void);
#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __NET_STORM_FILTER_CFG_H__ */