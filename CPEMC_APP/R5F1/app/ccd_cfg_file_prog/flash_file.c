#include "../app_common_prog/must_all_include.h"
#ifndef WINNT
#include "ipc_common.h"
#include "file_system.h"



// 1个Sector大小为1000H，4K空间
FILE_FAT_TABLE_STRUCT File_Fat_Table = {
    .Fat_flag = 0x87654321,
    .AppType  = "BM_ST_CPE200",  // 应用标识，不同应用可设置自己的关键字

    .File_Fat =
        {
            {
                .Name       = "G1.cfg",            // 配置文件0，根据需要重新命名 20K空间
                .Sector_ID  = 0,                   // 存储空间起始扇区
                .Sector_Num = 5,                   // 存储空间扇区数
                .Flash_Pro  = FLASH_PRO_CPU_DATA,  // Flash属性
            },
            {
                .Name       = "configured.ccd",    // 配置文件1，根据需要重新命名，分配128K空间
                .Sector_ID  = 5,                   // 存储空间起始扇区,1个扇区
                .Sector_Num = 96,                  // 存储空间扇区数32-- 32 *4=128K  96*4=384K
                .Flash_Pro  = FLASH_PRO_CPU_DATA,  // Flash属性
            },
            {
                // FAT 表结束标志
                .Name = "FAT_END",
            },
        },
};
#endif

uint8 sdam0_FileWr_Buf[2 * PII_CFG_BUFFLEN];  // 2 * 40K=80K
uint8 sdam0_FileRd_Buf[PII_CFG_BUFFLEN];      // 考虑CCD文件

uint32 sdam0_FileWr_Buf_wr_p;
uint32 sdam0_FileRd_Buf_rd_p;
MONITOR_FILE_INF_STRUCT	monitor_file_inf;

#ifndef WINNT
// p_filename--文件名指针，p_file_buff--存放文件内容缓存区指针，p_file_Len--文件长度，p_file_sum--文件校验和
int32 fl_GetCfgFile(char *p_filename, uint8 *p_file_buff, uint32 *p_file_Len, uint32 *p_file_sum)
{
    int32     ret_val;
    int32     file_handle;
    FILE_INFO file_info;

    file_handle = file_open(p_filename, FAT_MODE_R_OPEN);
    if (file_handle < 0)
    {
        return file_handle;
    }

    if (file_info_read(file_handle, &file_info) < 1)
    {
        file_close(file_handle, 0);
        return -10;
    }

    if (file_info.Size < 4)
    {
        file_close(file_handle, 0);
        return -11;
    }

    if (file_info.Size >= sizeof(sdam0_FileWr_Buf))
    {
        file_close(file_handle, 0);
        return -12;
    }

    if (file_info.File_Sum == 0xFFFFFFFF)
    {
        file_close(file_handle, 0);
        return -13;
    }

    *p_file_Len = file_info.Size;
    *p_file_sum = file_info.File_Sum;

    ret_val = file_read(p_file_buff, 0, file_info.Size, file_handle);
    if (ret_val <= 0)
    {
        file_close(file_handle, 0);
        return -14;
    }

    if (file_close(file_handle, 0) < 0)
    {  // 关闭文件出错
        return -15;
    }
    return TRUE;
}

// 输入：file_type--文件类型
// 输出：p_ret_val--返回错误码  ,p_file_size--读出的文件大小，p_ret_sum--文件32位校验和
// 返回：数据缓存区指针
uint8 *read_mu_st_file_prog(uint8 file_type, int32 *p_ret_val, uint32 *p_file_size, uint32 *p_ret_sum)
{
    uint32          file_sum_32;
    uint32          readBytes;
    uint32          cal_sum_length;
    register uint32 cal_sum_32;
    uint32         *p_uint32;
    register uint32 loop_i;

    *p_file_size = 0;
    if (file_type < FAT_ID_NUMBER)
    {
        *p_ret_val = fl_GetCfgFile(&File_Fat_Table.File_Fat[file_type].Name[0], &sdam0_FileWr_Buf[0], &readBytes, &file_sum_32);
        if ((*p_ret_val) < 0)
        {
            *p_ret_sum = 0;
            return NULL;
        }
    }
    else
    {
        *p_ret_val = GET_FILE_TYPE_ERR;
        *p_ret_sum = 0;
        return NULL;
    }

    *p_file_size = readBytes;
    *p_ret_sum   = file_sum_32;

    if (readBytes < 10)
    {
        *p_ret_val = GET_FILE_ZERO_NUMBER;  // 长度为空
        *p_ret_sum = 0;
        return NULL;
    }
    // 检查校验和
    cal_sum_length = ((readBytes + 3) / 4) * 4;
    for (loop_i = readBytes; loop_i < cal_sum_length; loop_i++)
    {
        sdam0_FileWr_Buf[loop_i] = 0;
    }

    cal_sum_length = cal_sum_length / 4;
    cal_sum_32     = 0;
    p_uint32       = (uint32 *)&sdam0_FileWr_Buf[0];
    for (loop_i = 0; loop_i < cal_sum_length; loop_i++)
    {
        cal_sum_32 = cal_sum_32 + (*p_uint32);
        p_uint32++;
    }
    if (cal_sum_32 != file_sum_32)
    {
        *p_ret_val = GET_FILE_SUM_NEQU;  // 校验和不正确
        *p_ret_sum = 0;
        return NULL;
    }

    if (readBytes >= File_Fat_Table.File_Fat[file_type].Sector_Num * FLASH_SECTOR_SIZE)
    {
        *p_ret_val = GET_FILE_BUFFER_FULL;
        *p_ret_sum = 0;
        return NULL;
    }
    *p_ret_val = SWITCH_ON;

    return &sdam0_FileWr_Buf[0];
}


///检查CCD、CFG文件校验和、长度是否改变
void check_cfg_file_change_10s(void)
{
static uint32 first_run=SWITCH_ON;
uint32	ccd_file_wr_number_new;
uint32	cfg_file_wr_number_new;
uint32	change_flag;
int8                   res_content[30] = {0};
int8                   res_para[42]    = {0};
INPUT_OPERATE_REPORT_INF_STRUCT Operate_Report_inf;


	change_flag =0;
//检查CCD是否改变
	ccd_file_wr_number_new=get_fatfile_download_num(FAT_CCD1_ID);
//检查CFG是否改变
	cfg_file_wr_number_new=get_fatfile_download_num(FAT_CFG1_ID);

	if(first_run==SWITCH_ON){
		monitor_file_inf.ccd_file_wr_number=ccd_file_wr_number_new;
		monitor_file_inf.cfg_file_wr_number=cfg_file_wr_number_new;
	}
	if(monitor_file_inf.ccd_file_wr_number!=ccd_file_wr_number_new){
		monitor_file_inf.ccd_file_wr_number=ccd_file_wr_number_new;
		change_flag =SWITCH_ON;
		sprintf(&res_content[0], "CCD文件");
		sprintf(&res_para[0], "更新正确");
		Operate_Report_inf.Operate_ID	=	OPERATE_DOWNLOAD_CCD_FILE;
	}
	if(monitor_file_inf.cfg_file_wr_number!=cfg_file_wr_number_new){
		monitor_file_inf.cfg_file_wr_number=cfg_file_wr_number_new;
		change_flag =SWITCH_ON;
		sprintf(&res_content[0], "CFG配置文件");
		sprintf(&res_para[0], "更新正确");
		Operate_Report_inf.Operate_ID	=	OPERATE_DOWNLOAD_CFG_FILE;
	}

	if(change_flag==SWITCH_ON){
		DevAlmState[RUN_PARAM_CONFIGURATION]=SWITCH_ON;			//置参数更新
		DevAlmStateChg[RUN_PARAM_CONFIGURATION]=SWITCH_ON;
		Operate_Report_inf.state_dis_mode = REPORT_NO_DIS_PARAM_TYPE;				//不显示参数
		Operate_Report_inf.Operate_result = 1;				//操作正确
		Input_Operate_Report_Save_Flash(&Operate_Report_inf,&res_content[0], &res_para[0]);
		tools_monitor_run_inf.base.Equ_alarm_state_flag |=(1<<EQU_ALARM_EXCHANGE_PARAMETER_ALM);			//改变参数
	}
	first_run = 0;

}


#endif
