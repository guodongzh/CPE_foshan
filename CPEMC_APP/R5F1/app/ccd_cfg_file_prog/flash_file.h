/******************************************************************************************
// Beijing Sifang Automation Co.,Ltd.
// Building 9,Fourth Avenue,Shangdi Information Industry Base,Haidian District
// (C) Copyright 2010,Beijing
// All Rights Reserved
//
//
// FileName:        LagrangeEX.h
// Programmer(s):   Duzhenhua ,2011-04-18
// Description:
*******************************************************************************************/
#ifndef _FLASH_FILE_H_
#define _FLASH_FILE_H_

// 文件序号
typedef enum
{
    FAT_CFG1_ID = 0,  // 0G1.cfg 序号
    FAT_CCD1_ID,      // 1CCD1

    FAT_ID_NUMBER
} PII_FAT_INF;

// 读文件出错
typedef enum
{

    GET_FILE_ZERO_NUMBER = 20,  // 20 文件长度为0
    GET_FILE_BUFFER_FULL,       // 21 长度缓存区超范围
    GET_FILE_SUM_NEQU,          // 22 SUM比较不等
    GET_FILE_TYPE_ERR,          // 23 文件类型不正确

} READ_FILE_ERR_INF_ENUM;

//监视文件信息
typedef struct
{
	uint32	ccd_file_wr_number;
	uint32	cfg_file_wr_number;
}MONITOR_FILE_INF_STRUCT;

// Flash信息 16MByte 4096个扇区 每个扇区为4096Byte
#ifdef WINNT
#define FLASH_PAGE_SIZE   (0x100)
#define FLASH_SECTOR_SIZE (0x1000)
#define FLASH_SECTOR_NUM  (0x1000)  // 4096 sectors
#endif
#define FLASH_TOTAL_SIZE (FLASH_SECTOR_SIZE * FLASH_SECTOR_NUM)  // 16M bytes

#define PII_CFG_BUFFLEN  (100 * FLASH_SECTOR_SIZE)  // 10 * 4K =40KByte

extern uint8 sdam0_FileWr_Buf[2 * PII_CFG_BUFFLEN];  // 2 * 40K=80K
extern uint8 sdam0_FileRd_Buf[PII_CFG_BUFFLEN];      // 考虑CCD文件

extern uint32 sdam0_FileWr_Buf_wr_p;
extern uint32 sdam0_FileRd_Buf_rd_p;

uint8 *read_mu_st_file_prog(uint8 file_type, int32 *p_ret_val, uint32 *p_file_size, uint32 *p_ret_sum);
void check_cfg_file_change_10s(void);

#endif