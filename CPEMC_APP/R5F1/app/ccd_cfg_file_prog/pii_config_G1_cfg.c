
#include <stdio.h>
#include "../app_common_prog/must_all_include.h"
#include "cfg_text_parse.h"

//插件类型
const int8 DIO_SLOT_NAME_DEF[5][10]={
//			  1	  2	   3	4		5
			"DI","DO","AI","OP","OP_QUIT",
};
// 光模块类型：Geth为PSCODE可视化普通千兆口，Geth_SV仍为FPGA直发SV口
const int8 SFP_TYPE_NAME_DEF[11][12]={
//			   0	 	 1	      2	       3	  4		  5			6		 7		  8       9
			"Meth_A","Meth_R","Geth_SV","Aurora","MC","FT3_S_R","FT3_R_R","FT3_S_S","IRIGB","Geth","Meth_PSCODE",
};

EQU_G1_CFG_INF_STRUCT Equ_G1_cfg_inf;

int8 read_G1_cfg_Sys_Cfg(void);
int8 Read_G1_cfg_Equ_Extern_Func_Def(void);
int8 read_G1_cfg_slot_cfg(void);
int8 read_G1_cfg_LED_cfg(void);
int8 read_G1_cfg_Alm_cfg(void);
int8 read_G1_cfg_Eth_SFP_cfg(void);
int8 read_G1_cfg_Relay_DI_Sub_Cfg_inf(void);
int8 read_G1_cfg_Relay_Analog_Sub_Cfg_inf(void);
int8 read_G1_cfg_Relay_DO_Pub_Cfg_inf(void);

/*
 * 兼容保留：
 * 当前 Core1 主启动链路已经改为通过 common/cfg_file_prase 统一读取 G1.cfg。
 * 这里保留旧入口，便于对比排查和兼容历史调用点，但不再作为主路径推荐使用。
 */
// 读G1.cfg配置文件，返回数据区指针
uint8 *read_G1_cfg_file(void)
{
    uint8 *p_file_content = NULL;
    uint32 filelen, FileCrc;
    int32  ret_val;
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];

    // 读取CCD配置文件
    p_file_content = read_mu_st_file_prog(FAT_CFG1_ID, &ret_val, &filelen, &FileCrc);  // G1.ccd

    if ((p_file_content == NULL) || (ret_val != SWITCH_ON))
    {
        tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_READ_CCD_CFG_ERROR_NUMBER] += 100;  // G1.cfg出错
        //		p_file_content =read_mu_st_file_prog(FAT_CFG2_ID, &ret_val,&filelen,&FileCrc);			//读G2.ccd
        if ((p_file_content == NULL) || (ret_val != 0))
        {
            tools_monitor_run_inf.base.Equ_test_inf[TEST_EQU_READ_CCD_CFG_ERROR_NUMBER] += 1000;  // G2.cfg出错
            sprintf(s1, "read G1.cfg file prog");
            sprintf(s2, "G1.cfg not found");
            sprintf(s3, "ret_code=%d", ret_val);
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return NULL;
        }
    }

    Equ_G1_cfg_inf.file_Cfg_Crc = FileCrc;
    Equ_G1_cfg_inf.file_cfg_Len = filelen;

    return p_file_content;
}

/*
 * 兼容保留：
 * 当前主路径由 common 在完成统一读文件后直接调用本函数，
 * 因此这里仍负责“把 G1.cfg 内容映射到旧业务结构”。
 */
// 解析G1.cfg文件主程序
void read_G1_cfg_sub_main(uint8 *p_cfgfile_content)
{
    CFG_TEXT_CTX_S text_ctx = {0};
    int8           s1[32];
    int8           s2[32];
    int8           s3[32];
    int32          ret_val;
    uint32         cfg_ok_flag;

    /*
     * G1.cfg 的字段映射仍保留在 Core1 应用侧，这里只统一使用 common 文本解析
     * 初始化入口，后续旧的 ini_GetVarStr() 调用会继续读取同一个解析上下文。
     */
    text_ctx.work_buf = &sdam0_FileRd_Buf[0];
    text_ctx.work_buf_size = (uint32)sizeof(sdam0_FileRd_Buf);
    ret_val = cfg_text_init(p_cfgfile_content, (uint32)strlen((const char *)p_cfgfile_content), &text_ctx);
    if (ret_val != 0)
    {
        sprintf(s1, "read_G1_cfg_sub_main");
        sprintf(s2, "G1.cfg Initialize err");
        sprintf(s3, "ret_code=%d", ret_val);
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return;
    }

    cfg_ok_flag = SWITCH_ON;
    if (read_G1_cfg_Sys_Cfg() == TRUE)
    {                                 // 从G1.Cfg中获得装置类型和特殊功能定义，装置类型正确即返回TRUE
        init_equ_func_define_main();  // 根据装置类型定义功能
        if (Read_G1_cfg_Equ_Extern_Func_Def() == FALSE)
        {  // 根据配置G1.cfg的配置重置装置功能
            cfg_ok_flag = 0;
        }
    }
    else
    {
        cfg_ok_flag = 0;
    }
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    if (read_G1_cfg_slot_cfg() != TRUE)
    {  // 根据G1.cfg的[Slot_Cfg]信息初始化各插件的配置
        cfg_ok_flag = 0;
    }
#endif

#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
	if(read_G1_cfg_mu_Sub_lib_main()!=TRUE)
	{	// 根据G1.cfg的[Mu_AD_Lib]和[Mu_FT3_Lib]信息 MU采集的配置
		cfg_ok_flag = 0;
	}
#endif

#ifdef MMI_SLOT_FUNC_RUN
    if (read_G1_cfg_LED_cfg() != TRUE)
    {  // 根据G1.cfg的[Led_Cfg]信息Led的配置
        cfg_ok_flag = 0;
    }
#endif
    if (read_G1_cfg_Alm_cfg() != TRUE)
    {  // 根据G1.cfg的[Alm_Cfg]信息告读警的配置
        cfg_ok_flag = 0;
    }

    if (read_G1_cfg_Eth_SFP_cfg() != TRUE)
    {  // 根据G1.cfg的[SFB_Cfg]信息光模块SFP端口信息
        cfg_ok_flag = 0;
    }
#ifdef	RELAY_MMS_FUNC_RUN
    if (read_G1_cfg_Relay_DI_Sub_Cfg_inf() != TRUE)
    {  // 根据G1.cfg的[Relay_DI_Sub_Cfg] [Relay_Analog_Sub_Cfg] [Relay_DO_Pub_Cfg]读入控保主机和MMS的信息
        cfg_ok_flag = 0;
    }
    if (read_G1_cfg_Relay_Analog_Sub_Cfg_inf() != TRUE)
    {
        cfg_ok_flag = 0;
    }
    if (read_G1_cfg_Relay_DO_Pub_Cfg_inf() != TRUE)
    {
        cfg_ok_flag = 0;
    }
#endif

    if (cfg_ok_flag == SWITCH_ON)
    {
        Equ_G1_cfg_inf.cfg_flag = SWITCH_ON;
    }

// 置以太网和can的all_comm_state_monitor_inf配置标志
#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
    all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[0].cfg_flag = SWITCH_ON;
    all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[1].cfg_flag = SWITCH_ON;
    if (Equ_G1_cfg_inf.MMI_G1_cfg_inf.cfg_flag == SWITCH_ON)
    {  // MMI面板投入
        all_DIO_comm_state_monitor_inf.can_comm_state_monitor_inf[2].cfg_flag = SWITCH_ON;
    }
#endif
}

// 根据字符串获得库号
// 输入p_int8--字符串
// 输出库号序，0xaaaa--没有找到 0xffff--没有找到,从0开始
uint16 cmp_equ_func_lib_string(uint8 *p_int8)
{
    uint16 ret_val;
    uint16 loop_road;

    ret_val = 0xffff;
    if (*p_int8 == 0)
    {
        return ret_val;
    }
    for (loop_road = 0; loop_road < sizeof(equ_func_define); loop_road++)
    {
        if (strcmp((char *)p_int8, (const char *)&MUST_EQU_FUNC_NAME[loop_road][0]) == 0)
        {  // 字符串相等
            ret_val = loop_road;
            break;
        }
    }
    if (loop_road >= sizeof(equ_func_define))
    {
        ret_val = 0xaaaa;
        return ret_val;
    }
    return ret_val;
}

// 功能：读G1.cfg的[Sys_Cfg]装置类型、时区
int8 read_G1_cfg_Sys_Cfg(void)
{
    int8  s1[32];
    int8  s2[32];
    int8  s3[32];
    char *str;
    char *p;
    int8  space = ' ';
    int32 i, len;

    sprintf(s1, "Sys_Cfg");
    // 读装置类型代码，用于程序功能配置
    sprintf(s2, "DevType_Code");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            Equ_G1_cfg_inf.DevType_Code = ini_str2hex(p);  
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }

    // 读装置类型名称
    sprintf(s2, "Equ_CCD_type");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            if (MAX_EQU_INF_NAME_LENGTH < len)
            {
                sprintf(s3, "len=%d>32", len);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            }
            for (i = 0; i < len; i++)
            {
                Equ_G1_cfg_inf.Equ_ccd_type[i] = p[i];
            }
            Equ_G1_cfg_inf.Equ_ccd_type[i] = 0;
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }

    // 读CCD版本
    sprintf(s2, "Equ_CCD_Ver");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            if (MAX_EQU_INF_NAME_LENGTH < len)
            {
                sprintf(s3, "len=%d>32", len);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            }
            for (i = 0; i < len; i++)
            {
                Equ_G1_cfg_inf.Equ_ccd_ver[i] = p[i];
            }
            Equ_G1_cfg_inf.Equ_ccd_ver[i] = 0;
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }

    // 读CCD_Factory
    sprintf(s2, "Equ_CCD_Factory");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, space, 0, &len);
        if (p)
        {
            if (MAX_EQU_INF_NAME_LENGTH < len)
            {
                sprintf(s3, "len=%d>32", len);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            }
            for (i = 0; i < len; i++)
            {
                Equ_G1_cfg_inf.Equ_ccd_Factory[i] = p[i];
            }
            Equ_G1_cfg_inf.Equ_ccd_Factory[i] = 0;
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }
 

    return TRUE;
}

// 功能：//功能：读G1.cfg的[Equ_Extern_Func_Def]扩展功能
int8 Read_G1_cfg_Equ_Extern_Func_Def(void)
{
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];
    int8   ret_val;
    char  *str;
    char  *p;
    char   split = ',';
    int32  i;
    int32  len;
    uint32 def_func_number;
    uint8  string_code[MAX_EXTERN_FUNC_NAME_NUMBER + 1];
    int32  loop_code;
    uint32 loop_i;
    uint32 lib_ID;
    uint8 *p_uint8;

    def_func_number = 0;
    sprintf(s1, "Equ_Extern_Func_Def");
    // 读扩展功能模块
    sprintf(s2, "DEF_Func_Num");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            def_func_number = ini_str2hex(p);  // 单位为分
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    for (loop_i = 0; loop_i < def_func_number; loop_i++)
    {
        sprintf(s2, "Equ_Func_%d", loop_i + 1);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            p = (char *)ini_splitStr(str, split, 0, &len);
            if (p)
            {
                if (len >= MAX_EXTERN_FUNC_NAME_NUMBER)
                {
                    sprintf(s3, "len=%d>64", len);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                    return FALSE;
                }
                // 为字符串定义
                for (loop_code = 0; loop_code < len; loop_code++)
                {
                    string_code[loop_code] = p[loop_code];
                }
                string_code[loop_code] = 0;
                lib_ID                 = cmp_equ_func_lib_string(&string_code[0]);
                if ((lib_ID == 0xffff) || (lib_ID == 0xaaaa) || (lib_ID > sizeof(EQU_FUNC_DEFINE_STRUCT)))
                {  // 字符串没有找到
                    sprintf(s3, "name not found");
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                    return FALSE;
                }
            }
            else
            {
                sprintf(s3, "not found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }

            p = (char *)ini_splitStr(str, split, 1, &len);
            if (p)
            {
                p_uint8 = (uint8 *)&equ_func_define;
                p_uint8 = p_uint8 + lib_ID;
                ret_val = ini_str2hex(p);
                if (ret_val == 0)
                {
                    *p_uint8 = SWITCH_OFF;
                }
                else if (ret_val == 1)
                {
                    *p_uint8 = SWITCH_ON;
                }
                else
                {
                    sprintf(s3, "val=%d!=0,1 err", ret_val);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 2, 0, 0);
                    return FALSE;
                }
            }
            else
            {
                sprintf(s3, "Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 2, 0, 0);
                return FALSE;
            }
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
    }
    return TRUE;
}

#if ((defined DI_SLOT_FUNC_RUN) || (defined DO_SLOT_FUNC_RUN) || (defined AI_SLOT_FUNC_RUN))
//根据字符串获得库号
//输入p_lib_name_int8--字符串
//输出库号序，p_each_name_lib_cfg--返回库指针
//返回 TRUE--找到库名称，FALSE--没有找到
int8  cmp_slot_name_string(int8 *p_slot_name_int8,uint8 *p_slot_type)		
{
int8	ret_val;
uint16	loop_road;

	ret_val = FALSE;

//先比较交流量
	for(loop_road=0;loop_road<5;loop_road++){
		if(strcmp((char *)p_slot_name_int8,(const char *)&DIO_SLOT_NAME_DEF[loop_road][0])==0){		//字符串相等			
			if(loop_road==0){
				*p_slot_type = DI_SLOT_A_TYPE;
			}
			else if(loop_road==1){
				*p_slot_type = DO_SLOT_A_TYPE;
			}
			else if(loop_road==2){
				*p_slot_type = AI_SLOT_A_TYPE;
			}
			else if(loop_road==3){
				*p_slot_type = OP_SLOT_A_TYPE;
			}
			else{
				*p_slot_type =OP_QUIT_SLOT_A_TYPE;
			}
			ret_val=TRUE;
			break;
		}
	}

	return ret_val;
}

// 功能：读各插件配置
int8 read_G1_cfg_slot_cfg(void)
{
    EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT *p_each_can_comm_state_monitor_inf;
    int8                                s1[32];
    int8                                s2[32];
    int8                                s3[32];
	int8								string_code[10];
    char								*str;
    char								*p;
    char                                split = ',';
    int32                               i, len;
    uint32                              loop_slot;
    uint8                               slot_type;
    uint8                               qd_flag;
	uint8								temp_uint8;
	int32								loop_code;
	uint8								slot_ID;
	int8								ret_val;
	uint16								DI_shake_time;

    sprintf(s1, "Slot_Cfg");
    Equ_DIO_G1_cfg_inf.DO_slot_qd_flag = 0;  
//读MMI配置	
	sprintf(s2, "MMI_cfg");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {

		p = (char *)ini_splitStr(str, split, 0, &len);
		if(p) {
			temp_uint8 = ini_str2hex(p);				//MMI投运
			if(temp_uint8==1){
				Equ_G1_cfg_inf.MMI_G1_cfg_inf.cfg_flag                       = SWITCH_ON;
				p_each_can_comm_state_monitor_inf                                =(EACH_CAN_COMM_STATE_MONITOR_INF_STRUCT*) &all_comm_state_monitor_inf.MMI_comm_state_monitor;
				p_each_can_comm_state_monitor_inf->cfg_flag                      = SWITCH_ON;
				p_each_can_comm_state_monitor_inf->not_rec_time_1s               = 1000;
				p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] = 0;
				p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] = 0;
				p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 1000;
				p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[1] = 1000;
			}
		}
		else{
			sprintf(s3,"not Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
			return	FALSE;
		}
	}
	else{
		sprintf(s3,"not Found2");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
		return	FALSE;
	}
//读遥信电源
	Equ_DIO_G1_cfg_inf.Yaoxin_Power_Level = 220;
	sprintf(s2, "YaoXin_Power");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {

		p = (char *)ini_splitStr(str, split, 0, &len);
		if(p) {
			temp_uint8 = ini_str2hex(p);				
			if((temp_uint8==220)||(temp_uint8==110)||(temp_uint8==48)||(temp_uint8==24)){
				Equ_DIO_G1_cfg_inf.Yaoxin_Power_Level = temp_uint8;
			}
			else{
				sprintf(s3,"YX U=%d err",temp_uint8);
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"not Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
			return	FALSE;
		}
	}
	else{
		sprintf(s3,"not Found2");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
		return	FALSE;
	}



//一共11个插件
    for (loop_slot = 0; loop_slot < 11; loop_slot++)
    {
        sprintf(s2, "Slot_%d", loop_slot + 1);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            // 读插件类型
            p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				if(len>=9){
					sprintf(s3,"name Len>9");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
					return	FALSE;
				}
				for(loop_code=0;loop_code<len;loop_code++){
					string_code[loop_code]=p[loop_code];
				}
				string_code[loop_code]=0;	
				if(string_code[0]==0x30){				//该位置没有插件
					continue;
				}
			}
			else{
				sprintf(s3,"no found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
//去抖延时
			p = (char *)ini_splitStr(str, split, 1, &len);
			if(p) {
				DI_shake_time = ini_str2hex(p);               
			}
			else{
				sprintf(s3,"no found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}
//经背板启动
			p = (char *)ini_splitStr(str, split, 2, &len);
			if(p) {
				qd_flag = ini_str2hex(p);
                if ((qd_flag != 0) && (qd_flag != 1))
                {
                    sprintf(s3, "qd=%d!=0,1", qd_flag);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 2, 0, 0);
                    return FALSE;
                }
			}
			else{
				sprintf(s3,"no found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"no found");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}
				
		ret_val = cmp_slot_name_string(&string_code[0],&slot_type);									//获得插件
		if( ret_val== FALSE){							//字符串没有找到
			sprintf(s3,"slot name No Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
			return	FALSE;
		}

		if (slot_type == DI_SLOT_A_TYPE)
        {  // 为DI插件
			if ((DI_shake_time>1000) || (DI_shake_time<5))
            {
                sprintf(s3, "shake=%d>1000,<5", DI_shake_time);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 2, 0, 0);
                return FALSE;
            }

            Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].cfg_flag = SWITCH_ON;
			Equ_DIO_G1_cfg_inf.DI_G1_cfg_inf[loop_slot].DI_Shake_Delay_ms =DI_shake_time;			//DI去抖延时
            p_each_can_comm_state_monitor_inf                                = &all_DIO_comm_state_monitor_inf.DI_comm_state_monitor[loop_slot];
            p_each_can_comm_state_monitor_inf->cfg_flag                      = SWITCH_ON;
            p_each_can_comm_state_monitor_inf->not_rec_time_1s               = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[1] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr_Break_All = SWITCH_ON;  // Add by jin-chx at 25 10 21 for Unexpect 1->0
            continue;
        }
        else if (slot_type == DO_SLOT_A_TYPE)
        {  // 为DO插件       
            Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].cfg_flag = SWITCH_ON;
            if (qd_flag == 1)
            {
                Equ_DIO_G1_cfg_inf.DO_G1_cfg_inf[loop_slot].qd_flag = SWITCH_ON;
                Equ_DIO_G1_cfg_inf.DO_slot_qd_flag                                = SWITCH_ON;  // DO插件经启动
            }
            p_each_can_comm_state_monitor_inf                                = &all_DIO_comm_state_monitor_inf.DO_comm_state_monitor[loop_slot];
            p_each_can_comm_state_monitor_inf->cfg_flag                      = SWITCH_ON;
            p_each_can_comm_state_monitor_inf->not_rec_time_1s               = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[1] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr_Break_All = SWITCH_ON;  // Add by jin-chx at 25 10 21 for Unexpect 1->0
            continue;
        }
        else if (slot_type == AI_SLOT_A_TYPE)
        {  // 为AI插件
			
			if(loop_slot>=5){					//AI的Can地址只有6个，只能放置0~4,或5~10
				slot_ID = loop_slot - 5;
			}
			else{
				slot_ID = loop_slot;
			}
			
            Equ_DIO_G1_cfg_inf.AI_G1_cfg_inf[slot_ID].cfg_flag = SWITCH_ON;
            p_each_can_comm_state_monitor_inf                                = &all_DIO_comm_state_monitor_inf.AI_comm_state_monitor[slot_ID];
            p_each_can_comm_state_monitor_inf->cfg_flag                      = SWITCH_ON;
            p_each_can_comm_state_monitor_inf->not_rec_time_1s               = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[1] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr_Break_All = SWITCH_ON;  // Add by jin-chx at 25 10 21 for Unexpect 1->0

            continue;
        }
		else if ((slot_type == OP_SLOT_A_TYPE)||(slot_type == OP_QUIT_SLOT_A_TYPE))
        {  // 为OP插件
			if(loop_slot<8){					//OP的Can地址只有3个，只能放置8~10
			    sprintf(s3, "OP slot8~10,err");
			    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
			    return FALSE;
			}
			
			slot_ID = loop_slot - 8;

			Equ_DIO_G1_cfg_inf.OP_slot_run_flag=SWITCH_ON;						//置OP插件投运标志
            Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[slot_ID].cfg_flag = SWITCH_ON;
			Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[slot_ID].DI_Shake_Delay_ms =DI_shake_time;			//DI去抖延时           
			Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[slot_ID].OP_slot_quit_flag=0;
			if(slot_type == OP_QUIT_SLOT_A_TYPE)
			{
				Equ_DIO_G1_cfg_inf.OP_G1_cfg_inf[slot_ID].OP_slot_quit_flag=SWITCH_ON;
			}
			
			p_each_can_comm_state_monitor_inf                                = &all_DIO_comm_state_monitor_inf.OP_comm_state_monitor[slot_ID];
            p_each_can_comm_state_monitor_inf->cfg_flag                      = SWITCH_ON;
            p_each_can_comm_state_monitor_inf->not_rec_time_1s               = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[0] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr[1] = 0;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[0] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.IdleCnt[1] = 1000;
            p_each_can_comm_state_monitor_inf->each_port_comm_inf.CommErr_Break_All = SWITCH_ON;  // Add by jin-chx at 25 10 21 for Unexpect 1->0

            continue;
        }
        else
        {
            sprintf(s3, "slot_type=%d,err", slot_type);
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }			
    }
    return TRUE;
}
#endif

#ifdef MMI_SLOT_FUNC_RUN
// 功能：读面板灯的配置
int8 read_G1_cfg_LED_cfg(void)
{
    int8                        s1[32];
    int8                        s2[32];
    int8                        s3[32];
    char                       *str;
    char                       *p;
    char                        split = ',';
    int32                       i, len;
    uint32                      Led_number;
    uint32                      loop_Led;
    uint32                      temp_val_uint32;
    EACH_LED_G1_CFG_INF_STRUCT *p_each_Led_G1_cfg_inf;
    uint8                       A_type_val;
    CCD_SARRD_STRUCT           *p_sAddr;

    Led_number = 0;
    sprintf(s1, "LED_Cfg");
    // 读灯个数
    sprintf(s2, "LED_Num");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            Led_number = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    for (loop_Led = 0; loop_Led < Led_number; loop_Led++)
    {
        sprintf(s2, "LED_%d", loop_Led + 1);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            // 读灯序号
            p = (char *)ini_splitStr(str, split, 0, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if ((temp_val_uint32 < 1) || (temp_val_uint32 > MAX_MMI_LED_NUMBER))
                {
                    sprintf(s3, "Led_ID=%d>56", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                    return FALSE;
                }
                temp_val_uint32 = temp_val_uint32 - 1;
            }
            else
            {
                sprintf(s3, "Led_ID Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }

            p_each_Led_G1_cfg_inf = &Equ_G1_cfg_inf.Led_G1_cfg_inf[temp_val_uint32];
            if (p_each_Led_G1_cfg_inf->cfg_flag != SWITCH_ON)
            {
                p_each_Led_G1_cfg_inf->sAddr_number = 0;
            }
            p_sAddr = &p_each_Led_G1_cfg_inf->sAddr[p_each_Led_G1_cfg_inf->sAddr_number];
            p_each_Led_G1_cfg_inf->sAddr_number++;
            if (p_each_Led_G1_cfg_inf->sAddr_number >= MAX_LED_SADDR_NUMBER)
            {
                sprintf(s3, "sAddr=%d Over", p_each_Led_G1_cfg_inf->sAddr_number);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            // 读A-类型
            p = (char *)ini_splitStr(str, split, 2, &len);
            if (p)
            {
                A_type_val = ini_str2hex(p);
                if (check_A_type_ok(A_type_val) == FALSE)
                {
                    sprintf(s3, "A_type=%d err", A_type_val);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 3, 0, 0);
                    return FALSE;
                }
                p_sAddr->A_Func_Slot_Type = A_type_val;
            }
            else
            {
                sprintf(s3, "A_type Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 3, 0, 0);
                return FALSE;
            }
            // 读B-插件序号
            p = (char *)ini_splitStr(str, split, 3, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if (check_B_Slot_ID_ok(A_type_val, temp_val_uint32) == FALSE)
                {
                    sprintf(s3, "A_type=%d,B_slot=%d err", A_type_val, temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 4, 0, 0);
                    return FALSE;
                }
                p_sAddr->B_Slot_ID = temp_val_uint32 - 1;
            }
            else
            {
                sprintf(s3, "B_slot Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 4, 0, 0);
                return FALSE;
            }
            // 读C-通道序号
            p = (char *)ini_splitStr(str, split, 4, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if (check_C_Road_ID_ok(A_type_val, temp_val_uint32) == FALSE)
                {
                    sprintf(s3, "A_type=%d,C_Road=%d err", A_type_val, temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 5, 0, 0);
                    return FALSE;
                }
                p_sAddr->C_Road_ID = temp_val_uint32 - 1;
            }
            else
            {
                sprintf(s3, "C_Road Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 5, 0, 0);
                return FALSE;
            }
            // 读D--成员类型
            p = (char *)ini_splitStr(str, split, 5, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if (check_D_member_ok(A_type_val, temp_val_uint32) == FALSE)
                {
                    sprintf(s3, "A_type=%d,D_mem=%d err", A_type_val, temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 6, 0, 0);
                    return FALSE;
                }
                p_sAddr->D_member_ID = temp_val_uint32;
            }
            else
            {
                sprintf(s3, "D_mem Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 6, 0, 0);
                return FALSE;
            }
            // 读灯属性(颜色)
            p = (char *)ini_splitStr(str, split, 6, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if (check_Led_Color_ok(temp_val_uint32) == FALSE)
                {
                    sprintf(s3, "Led_color=%d,err", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 7, 0, 0);
                    return FALSE;
                }
                if (p_each_Led_G1_cfg_inf->cfg_flag != SWITCH_ON)
                {  // 该点为第一点
                    p_each_Led_G1_cfg_inf->Led_Color = temp_val_uint32;
                }
                else
                {
                    if (p_each_Led_G1_cfg_inf->Led_Color != temp_val_uint32)
                    {
                        sprintf(s3, "color=%d,unsame", temp_val_uint32);
                        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 7, 0, 0);
                        return FALSE;
                    }
                }
            }
            else
            {
                sprintf(s3, "Led_color Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 7, 0, 0);
                return FALSE;
            }
            // 读灯是否保持
            p = (char *)ini_splitStr(str, split, 7, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if ((temp_val_uint32 != 1) && (temp_val_uint32 != 0))
                {
                    sprintf(s3, "Led_keep=%d,err", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 8, 0, 0);
                    return FALSE;
                }
                if (temp_val_uint32 == 1)
                {
                    temp_val_uint32 = SWITCH_ON;
                }
                else
                {
                    temp_val_uint32 = SWITCH_OFF;
                }
                if (p_each_Led_G1_cfg_inf->cfg_flag != SWITCH_ON)
                {  // 该点为第一点
                    p_each_Led_G1_cfg_inf->keep_flag = temp_val_uint32;
                }
                else
                {
                    if (p_each_Led_G1_cfg_inf->keep_flag != temp_val_uint32)
                    {
                        if (temp_val_uint32 == SWITCH_ON)
                        {
                            sprintf(s3, "keep=1,unsame");
                        }
                        else
                        {
                            sprintf(s3, "keep=0,unsame");
                        }
                        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 8, 0, 0);
                        return FALSE;
                    }
                }
            }
            else
            {
                sprintf(s3, "Led_keep Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 8, 0, 0);
                return FALSE;
            }
            // 读灯多Core逻辑
            p = (char *)ini_splitStr(str, split, 8, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if ((temp_val_uint32 != 1) && (temp_val_uint32 != 0))
                {
                    sprintf(s3, "Led_Logic=%d,err", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 9, 0, 0);
                    return FALSE;
                }
                if (temp_val_uint32 == 1)
                {
                    temp_val_uint32 = SWITCH_ON;
                }
                else
                {
                    temp_val_uint32 = SWITCH_OFF;
                }
                if (p_each_Led_G1_cfg_inf->cfg_flag != SWITCH_ON)
                {  // 该点为第一点
                    p_each_Led_G1_cfg_inf->mutil_Core_And_Logic_flag = temp_val_uint32;
                }
                else
                {
                    if (p_each_Led_G1_cfg_inf->mutil_Core_And_Logic_flag != temp_val_uint32)
                    {
                        if (temp_val_uint32 == SWITCH_ON)
                        {
                            sprintf(s3, "logic=1,unsame");
                        }
                        else
                        {
                            sprintf(s3, "logic=0,unsame");
                        }
                        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 9, 0, 0);
                        return FALSE;
                    }
                }
            }
            else
            {
                sprintf(s3, "Led_Logic Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 9, 0, 0);
                return FALSE;
            }

            p_each_Led_G1_cfg_inf->cfg_flag = SWITCH_ON;
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
    }
    return TRUE;
}
#endif

// 功能：读告警[Alm_Cfg]的配置
int8 read_G1_cfg_Alm_cfg(void)
{
    int8                        s1[32];
    int8                        s2[32];
    int8                        s3[32];
    char                       *str;
    char                       *p;
    char                        split = ',';
    int32                       i, len;
    uint32                      Alm_number;
    uint32                      loop_Alm;
    uint32                      temp_val_uint32;
    EACH_ALM_G1_CFG_INF_STRUCT *p_each_Alm_G1_cfg_inf;

    Alm_number = 0;
    sprintf(s1, "Alm_Cfg");
    // 读告警个数
    sprintf(s2, "Alm_Num");
    str = (char *)ini_GetVarStr(s1, s2, &i);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            Alm_number = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    for (loop_Alm = 0; loop_Alm < Alm_number; loop_Alm++)
    {
        sprintf(s2, "Alm_%d", loop_Alm + 1);
        str = (char *)ini_GetVarStr(s1, s2, &i);
        if (str != 0)
        {
            // 读告警序号
            p = (char *)ini_splitStr(str, split, 0, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if ((temp_val_uint32 < 1) || (temp_val_uint32 > MAX_ALARM_ITEM_NUMBER))
                {
                    sprintf(s3, "Alm_ID=%d>150", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                    continue;
                }
                temp_val_uint32 = temp_val_uint32 - 1;
            }
            else
            {
                sprintf(s3, "Alm_ID Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            p_each_Alm_G1_cfg_inf = &Equ_G1_cfg_inf.Alm_G1_cfg_inf[temp_val_uint32];

            // 点运行灯
            p = (char *)ini_splitStr(str, split, 2, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if (temp_val_uint32 == 1)
                {
                    p_each_Alm_G1_cfg_inf->run_alm_led_flag = SWITCH_ON;
                }
                else if (temp_val_uint32 == 0)
                {
                    p_each_Alm_G1_cfg_inf->run_alm_led_flag = SWITCH_OFF;
                }
                else
                {
                    sprintf(s3, "run Alm=%d!=0,1", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 3, 0, 0);
                    continue;
                }
            }
            else
            {
                sprintf(s3, "run Alm Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 3, 0, 0);
                return FALSE;
            }

            // 点装置异常灯
            p = (char *)ini_splitStr(str, split, 3, &len);
            if (p)
            {
                temp_val_uint32 = ini_str2hex(p);
                if (temp_val_uint32 == 1)
                {
                    p_each_Alm_G1_cfg_inf->equ_err_led_flag = SWITCH_ON;
                }
                else if (temp_val_uint32 == 0)
                {
                    p_each_Alm_G1_cfg_inf->equ_err_led_flag = SWITCH_OFF;
                }
                else
                {
                    sprintf(s3, "Equ Err=%d!=0,1", temp_val_uint32);
                    input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 4, 0, 0);
                    continue;
                }
            }
            else
            {
                sprintf(s3, "Equ Err Not Found");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 4, 0, 0);
                return FALSE;
            }
            p_each_Alm_G1_cfg_inf->cfg_flag = SWITCH_ON;
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
            return FALSE;
        }
    }
    return TRUE;
}

// 比较版本、装置类型、厂家是否相等
void cmp_ccd_equ_type_inf_ok(void)
{
    uint16 err_flag;
    uint16 cfg_string_len;
    uint16 ccd_string_len;
    uint16 loop_i;
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];

    // 比较版本是否相等
    err_flag       = 0;
    cfg_string_len = strlen((char *)&Equ_G1_cfg_inf.Equ_ccd_ver[0]);
    ccd_string_len = strlen((char *)&All_ccd_Equ_inf.Equ_ccd_ver[0]);
    if (ccd_string_len == cfg_string_len)
    {
        for (loop_i = 0; loop_i < ccd_string_len; loop_i++)
        {
            if (Equ_G1_cfg_inf.Equ_ccd_ver[loop_i] != All_ccd_Equ_inf.Equ_ccd_ver[loop_i])
            {
                err_flag = SWITCH_ON;
                break;
            }
        }
    }
    else
    {
        err_flag = SWITCH_ON;
    }
    if (err_flag == SWITCH_ON)
    {
        sprintf(s1, "configVersion");
        sprintf(s2, "CFG!=CCD");
        sprintf(s3, "Not Eq ");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }

    // 比较厂家是否相等
    err_flag       = 0;
    cfg_string_len = strlen((char *)&Equ_G1_cfg_inf.Equ_ccd_Factory[0]);
    ccd_string_len = strlen((char *)&All_ccd_Equ_inf.Equ_ccd_Factory[0]);
    if (ccd_string_len == cfg_string_len)
    {
        for (loop_i = 0; loop_i < ccd_string_len; loop_i++)
        {
            if (Equ_G1_cfg_inf.Equ_ccd_Factory[loop_i] != All_ccd_Equ_inf.Equ_ccd_Factory[loop_i])
            {
                err_flag = SWITCH_ON;
                break;
            }
        }
    }
    else
    {
        err_flag = SWITCH_ON;
    }
    if (err_flag == SWITCH_ON)
    {
        sprintf(s1, "manufacturer");
        sprintf(s2, "CFG!=CCD");
        sprintf(s3, "Not Eq ");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }

    // 比较CFG和CCD设备名称是否相等
    err_flag       = 0;
    cfg_string_len = strlen((char *)&Equ_G1_cfg_inf.Equ_ccd_type[0]);
    ccd_string_len = strlen((char *)&All_ccd_Equ_inf.Equ_ccd_type[0]);
    if (ccd_string_len == cfg_string_len)
    {
        for (loop_i = 0; loop_i < ccd_string_len; loop_i++)
        {
            if (Equ_G1_cfg_inf.Equ_ccd_type[loop_i] != All_ccd_Equ_inf.Equ_ccd_type[loop_i])
            {
                err_flag = SWITCH_ON;
                break;
            }
        }
    }
    else
    {
        err_flag = SWITCH_ON;
    }
    if (err_flag == SWITCH_ON)
    {
        sprintf(s1, "Equ_type");
        sprintf(s2, "CFG!=CCD");
        sprintf(s3, "Not Eq ");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
    }
}

//根据字符串获得库号
//输入p_lib_name_int8--字符串
//输出库号序，p_each_name_lib_cfg--返回库指针
//返回 TRUE--找到库名称，FALSE--没有找到
int8  cmp_SFP_name_string(int8 *p_SFP_name_int8,uint8 *p_SFP_type)		
{
int8	ret_val;
uint16	loop_road;

	ret_val = FALSE;

//先比较交流量
	for(loop_road=0;loop_road<(sizeof(SFP_TYPE_NAME_DEF)/sizeof(SFP_TYPE_NAME_DEF[0]));loop_road++){
		if(strcmp((char *)p_SFP_name_int8,(const char *)&SFP_TYPE_NAME_DEF[loop_road][0])==0){		//字符串相等
			if(loop_road==0){
				*p_SFP_type = ETH_SFP_METH_A_TYPE;
			}
			else if(loop_road==1){
				*p_SFP_type = ETH_SFP_METH_R_TYPE;
			}
			else if(loop_road==2){
				*p_SFP_type = ETH_SFP_GETH_SV_TYPE;
			}
			else if(loop_road==3){
				*p_SFP_type = ETH_SFP_AURORA_TYPE;
			}
			else if(loop_road==4){
				*p_SFP_type = ETH_SFP_MC_TYPE;
			}
			else if(loop_road==5){					//FT3发收
				*p_SFP_type = FT3_SFP_S_R_TYPE;
			}
			else if(loop_road==6){					//FT3双收
				*p_SFP_type = FT3_SFP_R_R_TYPE;
			}
			else if(loop_road==7){					//FT3双发
				*p_SFP_type = FT3_SFP_S_S_TYPE;
			}
			else if(loop_road==8){
				*p_SFP_type = IRIGB_SFP_TYPE;
			}
			else if(loop_road==9){
				*p_SFP_type = ETH_SFP_GETH_TYPE;
			}
			else if(loop_road==10){
				*p_SFP_type = ETH_SFP_METH_PSCODE_TYPE;
			}
			else{
				*p_SFP_type = 0;
			}
			ret_val=TRUE;
			break;
		}
	}

	return ret_val;
}

// 解析以太网光模块配置信息
int8 read_G1_cfg_Eth_SFP_cfg(void)
{
    char       s1[32];
    char       s2[32];
    char       s3[32];
	int8	   string_code[10];
    char      *str, *p;
    const char split = ',';
    int32      len;
    uint32     SFP_number;
    uint32     loop_port;
	int32		loop_code;
	uint8		SFP_type;
	ETH_SFP_NET_INF_STRUCT	*p_Eth_SFP_Net_inf;
	uint32		Net_type;
	int8	ret_val;

    sprintf(s1, "Eth_SFP_Cfg");
    sprintf(s2, "Eth_SFP_Number");  //光模块个数
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            SFP_number = ini_str2hex(p);
            if ((0 == SFP_number) || (SFP_number > MAX_ETH_NETPORT_NUMBER))  // MAX_ETH_NETPORT_NUMBER--最大以太网端口数
            {
                sprintf(s3, "Num=%d Over", SFP_number);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
            Equ_G1_cfg_inf.Eth_SFP_Number = SFP_number;
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

	
	for (loop_port = 0; loop_port < SFP_number; loop_port++)
    {
		p_Eth_SFP_Net_inf=&Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_port];
		sprintf(s2, "Eth_SFP_%d",loop_port+1);
		str = (char *)ini_GetVarStr(s1, s2, &len);
		if (str != 0)
		{
			p = (char *)ini_splitStr(str, split, 0, &len);		//读模块类型
			if (p)
			{
				for(loop_code=0;loop_code<len;loop_code++){
					string_code[loop_code]=p[loop_code];
				}
				string_code[loop_code]=0;	
				if(string_code[0]==0x30){				//该位置没有SFP
					p_Eth_SFP_Net_inf->SFP_Type=0;
					continue;
				}
				
				ret_val = cmp_SFP_name_string(&string_code[0],&SFP_type);									//获得插件
				if( ret_val== FALSE){							//字符串没有找到
					sprintf(s3,"SFP name No Found1");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
					return	FALSE;
				}
				p_Eth_SFP_Net_inf->SFP_Type=SFP_type;
			}
			else{
				sprintf(s3,"SFP Type No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
			
			p = (char *)ini_splitStr(str, split, 1, &len);		//读网络类型
			if (p)
			{
				Net_type= ini_str2hex(p);
				if(Net_type==0){					//FT3
					p_Eth_SFP_Net_inf->CommPortCfg=FT3_TYPE_NET;					
				}
				else if(Net_type==1){			//点对点
					p_Eth_SFP_Net_inf->CommPortCfg=GOOSESUB_SINGLE_NET;
				}
				else if(Net_type==2){			//同源双网
					p_Eth_SFP_Net_inf->CommPortCfg=GOOSESUB_DOUBLE_NET;
				}
				else if(Net_type==3){			//异源双网
					p_Eth_SFP_Net_inf->CommPortCfg=GOOSESUB_2SOURCE_NET;
				}
				else{					
					sprintf(s3,"Net=%d Err",Net_type);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}
				if(p_Eth_SFP_Net_inf->SFP_Type>IRIGB_SFP_TYPE){
					sprintf(s3,"=%XH Not SFP Err",p_Eth_SFP_Net_inf->SFP_Type);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}
				p_Eth_SFP_Net_inf->SFP_run_cfg=SWITCH_ON;
				if((p_Eth_SFP_Net_inf->SFP_Type==ETH_SFP_METH_TYPE)
				   ||(p_Eth_SFP_Net_inf->SFP_Type==ETH_SFP_GETH_SV_TYPE)
				   ||(p_Eth_SFP_Net_inf->SFP_Type==ETH_SFP_GETH_TYPE))
				{			//为百兆、千兆以太网
					all_comm_state_monitor_inf.base.eth_comm_state_monitor_inf[loop_port].cfg_flag = SWITCH_ON;
				}
			}
			else{
				sprintf(s3,"Net Type No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}		
		}
		else
		{
			sprintf(s3, "Not Found");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
			return FALSE;
		}
                r1_cfg_info.sfp_type[loop_port] = p_Eth_SFP_Net_inf->SFP_Type;
	}
        r1_cfg_info.flag |= R1_CFG_PRASE_SFP_TYPE;
        memcpy((uint8_t *)&r1_cfg_info_shm, (uint8_t *)&r1_cfg_info, sizeof(r1_cfg_info_shm));
        CacheP_wb((uint8_t *)&r1_cfg_info_shm, sizeof(r1_cfg_info_shm), CacheP_TYPE_ALL);
    return TRUE;

}

int8 Get_each_Road_sAddr_inf(int8 *p_s1, int8 *p_s2, CCD_SARRD_STRUCT *p_ccd_sAddr)
{
    const char Dot_split = '.';
    char       s3[32];
    char      *str, *p;
    int32      len;

    str = (char *)ini_GetVarStr(p_s1, p_s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, Dot_split, 0, &len);
        if (p)
        {
            p_ccd_sAddr->A_Func_Slot_Type = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "A_Func Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 1, 0, 0);
            return FALSE;
        }

        p = (char *)ini_splitStr(str, Dot_split, 1, &len);
        if (p)
        {
            p_ccd_sAddr->B_Slot_ID = ini_str2hex(p);
            if (p_ccd_sAddr->B_Slot_ID == 0)
            {
                sprintf(s3, "B_Slot=0");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 2, 0, 0);
                return FALSE;
            }
            p_ccd_sAddr->B_Slot_ID = p_ccd_sAddr->B_Slot_ID - 1;
        }
        else
        {
            sprintf(s3, "B Slot Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 2, 0, 0);
            return FALSE;
        }

        p = (char *)ini_splitStr(str, Dot_split, 2, &len);
        if (p)
        {
            p_ccd_sAddr->C_Road_ID = ini_str2hex(p);
            if (p_ccd_sAddr->C_Road_ID == 0)
            {
                sprintf(s3, "C_Road_ID=0");
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 3, 0, 0);
                return FALSE;
            }
            p_ccd_sAddr->C_Road_ID = p_ccd_sAddr->C_Road_ID - 1;
        }
        else
        {
            sprintf(s3, "C_Road Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 3, 0, 0);
            return FALSE;
        }
        p = (char *)ini_splitStr(str, Dot_split, 3, &len);
        if (p)
        {
            p_ccd_sAddr->D_member_ID = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "D member Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 4, 0, 0);
            return FALSE;
        }

        p = (char *)ini_splitStr(str, Dot_split, 4, &len);
        if (p)
        {
            p_ccd_sAddr->E_GoDataType = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "E member Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 5, 0, 0);
            return FALSE;
        }
        p = (char *)ini_splitStr(str, Dot_split, 5, &len);
        if (p)
        {
            p_ccd_sAddr->F_Yaban_ID = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "F Yaban Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 6, 0, 0);
            return FALSE;
        }
        p = (char *)ini_splitStr(str, Dot_split, 6, &len);
        if (p)
        {
            p_ccd_sAddr->G_Bak = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "G Bak Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 7, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 0, 0, 0);
        return FALSE;
    }

    if (check_A_type_ok(p_ccd_sAddr->A_Func_Slot_Type) == FALSE)
    {  // 检查类型A的正确性
        sprintf(s3, "A_Type=%d,err", p_ccd_sAddr->A_Func_Slot_Type);
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 1, 0, 0);
        return FALSE;
    }

    if (check_B_Slot_ID_ok(p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->B_Slot_ID + 1) == FALSE)
    {  // 检查插件序号的正确性
        sprintf(s3, "A_Type=%d,B_Slot=%d err", p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->B_Slot_ID);
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 2, 0, 0);
        return FALSE;
    }

    if (check_C_Road_ID_ok(p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->C_Road_ID + 1) == FALSE)
    {  // 检查通道序号的正确性
        sprintf(s3, "A_Type=%d,C_Road=%d err", p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->C_Road_ID);
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 3, 0, 0);
        return FALSE;
    }

    if (check_D_member_ok(p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->D_member_ID) == FALSE)
    {  // 检查D成员类型的正确性
        sprintf(s3, "A_Type=%d,D_Mem=%d err", p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->D_member_ID);
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 4, 0, 0);
        return FALSE;
    }

    if (check_E_data_type_ok(p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->E_GoDataType) == FALSE)
    {  // 检查E数据类型的正确性
        sprintf(s3, "A_Type=%d,E_TP=%d err", p_ccd_sAddr->A_Func_Slot_Type, p_ccd_sAddr->E_GoDataType);
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, p_s1, p_s2, &s3[0], 5, 0, 0);
        return FALSE;
    }
    return TRUE;
}

#ifdef	RELAY_MMS_FUNC_RUN
// 解析[Relay_DI_Sub_Cfg]
int8 read_G1_cfg_Relay_DI_Sub_Cfg_inf(void)
{
    char                            s1[32];
    char                            s2[32];
    char                            s3[32];
    char                           *str, *p;
    const char                      split       = ',';
    const char                      Colon_split = ':';
    int32                           len;
    EACH_TYPE_RELAY_MMS_CFG_STRUCT *p_each_type_relay_mms_cfg;
    uint32                          loop_i;
    uint32                          loop_road;
    uint32                          cfg_number;
    CCD_SARRD_STRUCT               *p_ccd_sAddr;

    // 读[Relay_DI_Sub_Cfg]
    p_each_type_relay_mms_cfg = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DI_Sub_inf;
    // 读Mac地址
    sprintf(s1, "Relay_DI_Sub_Cfg");
    sprintf(s2, "DI_Sub1_Dest_Mac");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        for (loop_i = 0; loop_i < 6; loop_i++)
        {
            p = (char *)ini_splitStr(str, Colon_split, loop_i, &len);
            if (p)
            {
                p_each_type_relay_mms_cfg->Mac_addr[loop_i] = ini_str2hex(p);
            }
            else
            {
                sprintf(s3, "Mac[%d] Not Found", loop_i + 1);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_i + 1, 0, 0);
                return FALSE;
            }
        }
    }
    else
    {
        sprintf(s3, "Mac Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    // 读Can地址
    sprintf(s1, "Relay_DI_Sub_Cfg");
    sprintf(s2, "DI_Sub1_Dest_Can");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            p_each_type_relay_mms_cfg->can_addr = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "Can ID Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Can ID Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }

    // 读DI_Sub1_Num个数
    sprintf(s1, "Relay_DI_Sub_Cfg");
    sprintf(s2, "DI_Sub1_Num");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            cfg_number = ini_str2hex(p);
            if (cfg_number >= MAX_RELAY_MMS_CFG_NUMBER)
            {
                sprintf(s3, "=%d>256", cfg_number);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }
    p_each_type_relay_mms_cfg->cfg_number = cfg_number;

    for (loop_road = 0; loop_road < cfg_number; loop_road++)
    {
        p_ccd_sAddr = &p_each_type_relay_mms_cfg->Relay_mms_Road_inf[loop_road].ccd_sAddr;
        sprintf(s1, "Relay_DI_Sub_Cfg");
        sprintf(s2, "DI_Sub1_%d", loop_road + 1);

        if (Get_each_Road_sAddr_inf(s1, s2, p_ccd_sAddr) == FALSE)
        {
            return FALSE;
        }
        p_each_type_relay_mms_cfg->Relay_mms_Road_inf[loop_road].Relay_mms_cfg = SWITCH_ON;
    }
    p_each_type_relay_mms_cfg->cfg_flag = SWITCH_ON;
    return TRUE;
}

// 解析[Relay_Analog_Sub_Cfg]
int8 read_G1_cfg_Relay_Analog_Sub_Cfg_inf(void)
{
    char                            s1[32];
    char                            s2[32];
    char                            s3[32];
    char                           *str, *p;
    const char                      split       = ',';
    const char                      Colon_split = ':';
    int32                           len;
    EACH_TYPE_RELAY_MMS_CFG_STRUCT *p_each_type_Analog_mms_cfg;
    uint32                          loop_i;
    uint32                          loop_road;
    uint32                          cfg_number;
    CCD_SARRD_STRUCT               *p_ccd_sAddr;

    // 读[Relay_Analog_Sub_Cfg]
    p_each_type_Analog_mms_cfg = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_Analog_Sub_inf;
    // 读Mac地址
    sprintf(s1, "Relay_Analog_Sub_Cfg");
    sprintf(s2, "Ana_Sub1_Dest_Mac");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        for (loop_i = 0; loop_i < 6; loop_i++)
        {
            p = (char *)ini_splitStr(str, Colon_split, loop_i, &len);
            if (p)
            {
                p_each_type_Analog_mms_cfg->Mac_addr[loop_i] = ini_str2hex(p);
            }
            else
            {
                sprintf(s3, "Mac[%d] Not Found", loop_i + 1);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_i + 1, 0, 0);
                return FALSE;
            }
        }
    }
    else
    {
        sprintf(s3, "Mac Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    // 读Can地址
    sprintf(s1, "Relay_Analog_Sub_Cfg");
    sprintf(s2, "Ana_Sub1_Dest_Can");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            p_each_type_Analog_mms_cfg->can_addr = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "Can ID Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Can ID Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }

    // 读Ana_Sub1_Num个数
    sprintf(s1, "Relay_Analog_Sub_Cfg");
    sprintf(s2, "Ana_Sub1_Num");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            cfg_number = ini_str2hex(p);
            if (cfg_number >= MAX_RELAY_MMS_CFG_NUMBER)
            {
                sprintf(s3, "=%d>256", cfg_number);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }
    p_each_type_Analog_mms_cfg->cfg_number = cfg_number;

    for (loop_road = 0; loop_road < cfg_number; loop_road++)
    {
        p_ccd_sAddr = &p_each_type_Analog_mms_cfg->Relay_mms_Road_inf[loop_road].ccd_sAddr;
        sprintf(s1, "Relay_Analog_Sub_Cfg");
        sprintf(s2, "Ana_Sub1_%d", loop_road + 1);
        if (Get_each_Road_sAddr_inf(s1, s2, p_ccd_sAddr) == FALSE)
        {
            return FALSE;
        }
        p_each_type_Analog_mms_cfg->Relay_mms_Road_inf[loop_road].Relay_mms_cfg = SWITCH_ON;
    }
    p_each_type_Analog_mms_cfg->cfg_flag = SWITCH_ON;
    return TRUE;
}

// 解析[Relay_DO_Pub_Cfg]
int8 read_G1_cfg_Relay_DO_Pub_Cfg_inf(void)
{
    char                            s1[32];
    char                            s2[32];
    char                            s3[32];
    char                           *str, *p;
    const char                      split       = ',';
    const char                      Colon_split = ':';
    int32                           len;
    EACH_TYPE_RELAY_MMS_CFG_STRUCT *p_each_type_Relay_DO_Pub_Cfg;
    uint32                          loop_i;
    uint32                          loop_road;
    uint32                          cfg_number;
    CCD_SARRD_STRUCT               *p_ccd_sAddr;

    // 读[Relay_DO_Pub_Cfg]
    p_each_type_Relay_DO_Pub_Cfg = &Equ_G1_cfg_inf.all_Relay_mms_cfg_inf.Relay_MMS_DO_Pub_inf;
    // 读Mac地址
    sprintf(s1, "Relay_DO_Pub_Cfg");
    sprintf(s2, "DO_Pub1_Src_Mac");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        for (loop_i = 0; loop_i < 6; loop_i++)
        {
            p = (char *)ini_splitStr(str, Colon_split, loop_i, &len);
            if (p)
            {
                p_each_type_Relay_DO_Pub_Cfg->Mac_addr[loop_i] = ini_str2hex(p);
            }
            else
            {
                sprintf(s3, "Mac[%d] Not Found", loop_i + 1);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], loop_i + 1, 0, 0);
                return FALSE;
            }
        }
    }
    else
    {
        sprintf(s3, "Mac Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
        return FALSE;
    }

    // 读Can地址
    sprintf(s1, "Relay_DO_Pub_Cfg");
    sprintf(s2, "DO_Pub1_Src_Can");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            p_each_type_Relay_DO_Pub_Cfg->can_addr = ini_str2hex(p);
        }
        else
        {
            sprintf(s3, "Can ID Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Can ID Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }

    // 读DO_Pub1_Num个数
    sprintf(s1, "Relay_DO_Pub_Cfg");
    sprintf(s2, "DO_Pub1_Num");
    str = (char *)ini_GetVarStr(s1, s2, &len);
    if (str != 0)
    {
        p = (char *)ini_splitStr(str, split, 0, &len);
        if (p)
        {
            cfg_number = ini_str2hex(p);
            if (cfg_number >= MAX_RELAY_MMS_CFG_NUMBER)
            {
                sprintf(s3, "=%d>256", cfg_number);
                input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
                return FALSE;
            }
        }
        else
        {
            sprintf(s3, "Not Found");
            input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            return FALSE;
        }
    }
    else
    {
        sprintf(s3, "Not Found");
        input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 0, 0, 0);
        return FALSE;
    }
    p_each_type_Relay_DO_Pub_Cfg->cfg_number = cfg_number;

    for (loop_road = 0; loop_road < cfg_number; loop_road++)
    {
        p_ccd_sAddr = &p_each_type_Relay_DO_Pub_Cfg->Relay_mms_Road_inf[loop_road].ccd_sAddr;
        sprintf(s1, "Relay_DO_Pub_Cfg");
        sprintf(s2, "DO_Pub1_%d", loop_road + 1);
        if (Get_each_Road_sAddr_inf(s1, s2, p_ccd_sAddr) == FALSE)
        {
            return FALSE;
        }

        p_each_type_Relay_DO_Pub_Cfg->Relay_mms_Road_inf[loop_road].Relay_mms_cfg = SWITCH_ON;
    }
    p_each_type_Relay_DO_Pub_Cfg->cfg_flag = SWITCH_ON;
    return TRUE;
}
#endif