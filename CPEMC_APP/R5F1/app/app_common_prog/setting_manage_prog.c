#include "must_all_include.h"

EQU_ALL_SETTING_STRUCT Equ_all_Setting;
int32                  read_setting_from_flash(uint32 flash_sector_ID, uint32 *p_ret_val);
void                   set_default_setting_prog(void);
bool is_bit_match(uint32_t value,const uint32_t *bit_mask_array,uint32_t array_size);

void init_equ_setting_prog(void)
{
    uint32 param_ID;
    uint32 ret_val;
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];

    if (read_setting_from_flash(SETTING_FLASH_SECTOR_ID, &ret_val) == FALSE)
    {
        if (read_setting_from_flash(SETTING_BAK_FLASH_SECTOR_ID, &ret_val) == FALSE)
        {
            sprintf(s1, "Read setting Flash");
            sprintf(s2, "Err ret_Val=%d", ret_val);
            sprintf(s3, "GS SV Pub eth Port Err");
            input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
            set_default_setting_prog();  // 设置默认定值
            return;
        }
    }

    if (check_setting_param_ok(&Equ_all_Setting, &param_ID,SWITCH_ON) == FALSE)
    {                                // 检查参数是否正确
        set_default_setting_prog();  // 设置默认定值
        return;
    }

    refresh_equ_setting_app();  // 定值启用
}
//默认所有网口均不发送
void set_default_setting_prog(void)
{
    uint32 setting_len;

    Equ_all_Setting.cfg_flag                                                                   = SETTING_CFG_FLAG;
    Equ_all_Setting.Must_cpu_Settbl.setting_number=RT_SETTING_ITEM_NUMBER;
	Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32     = 0;
 	Equ_all_Setting.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32		   = 0;
 	Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32	   = 0;

    setting_len         = (sizeof(Equ_all_Setting) / 4) - 1;
    Equ_all_Setting.sum = sys_CalcCheckSum_32((uint32 *)&Equ_all_Setting, setting_len);
}

// 检查定值参数是否正确
//set_setting_err_flag--需要告警标志，SWITCH_ON--告警
int32 check_setting_param_ok(EQU_ALL_SETTING_STRUCT *p_equ_setting, uint32 *p_param_ID,uint32 set_setting_err_flag)
{
    int8   s1[32];
    int8   s2[32];
    int8   s3[32];

#if ((defined GOOSEPUB_FUNC_RUN)||(defined ETH_MONITOR_SV_PUB_FUNC_RUN)||(defined GETH_SV_PUB_FUNC_RUN))
	uint32	bit_map;
	uint32	loop_port;
#endif

#ifdef	GOOSEPUB_FUNC_RUN
	if((p_equ_setting->Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32 & p_equ_setting->Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32)!=0)
	{
		if(set_setting_err_flag==SWITCH_ON){
			sprintf(s1, "GSPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32);
			sprintf(s2, "SVPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32);
			sprintf(s3, "Port same");
			input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
		}
		*p_param_ID = 12;
		return FALSE;
	}

	if((p_equ_setting->Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32 & p_equ_setting->Must_cpu_Settbl.Settings[ SET_GTHPUB_PORT].setting_value.Value_uint32)!=0)
	{
		if(set_setting_err_flag==SWITCH_ON){
			sprintf(s1, "GSPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32);
			sprintf(s2, "GthPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
			sprintf(s3, "Port same");
			input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
		}
		*p_param_ID = 13;
		return FALSE;
	}
#endif

#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN
        // 检查百兆SV监视端口是否与千兆网SV发布端口相同
	if((p_equ_setting->Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32 & p_equ_setting->Must_cpu_Settbl.Settings[ SET_GTHPUB_PORT].setting_value.Value_uint32)!=0)
	{
		if(set_setting_err_flag==SWITCH_ON){
			sprintf(s1, "SVPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32);
			sprintf(s2, "GthPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
			sprintf(s3, "Port same");
			input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
		}
		*p_param_ID = 14;
		return FALSE;
	}

//比较端口类型与发送类型是否一致
//判断SV发送端口SVPub
	bit_map =1;
	for(loop_port=0;loop_port<16;loop_port++)
	{
		if((p_equ_setting->Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32 & bit_map)!=0)
		{
			if((Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_port].SFP_Type!=ETH_SFP_METH_TYPE)&&(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_port].SFP_Type!=IRIGB_SFP_TYPE))
			{
				sprintf(s3, "Setting param ");
				sprintf(s2, "SVPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32);
				sprintf(s3, "p=%d no Meth",loop_port+1);
				input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
				*p_param_ID = 20;
				return FALSE;
			}
		}
		bit_map = bit_map * 4;
	}
#endif

#ifdef GETH_SV_PUB_FUNC_RUN
//比较端口类型与发送类型是否一致
//判断千兆网发送端口
	bit_map =1;
	for(loop_port=0;loop_port<16;loop_port++)
	{
		if((p_equ_setting->Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32 & bit_map)!=0)
		{
			if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_port].SFP_Type!=ETH_SFP_GETH_SV_TYPE)
			{
				sprintf(s3, "Setting param ");
				sprintf(s2, "GethPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_GTHPUB_PORT].setting_value.Value_uint32);
				sprintf(s3, "p=%d no Geth",loop_port+1);
				input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
				*p_param_ID = 21;
				return FALSE;
			}
		}
		bit_map = bit_map * 4;
	}
#endif

#ifdef	GOOSEPUB_FUNC_RUN
//比较端口类型与发送类型是否一致
//判断GoosePub
	bit_map =1;
	for(loop_port=0;loop_port<16;loop_port++)
	{
		if((p_equ_setting->Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32 & bit_map)!=0)
		{
			if(Equ_G1_cfg_inf.Eth_SFP_Net_Inf[loop_port].SFP_Type!=ETH_SFP_METH_TYPE)
			{
				sprintf(s1, "Setting param ");
				sprintf(s2, "GsPub=%XH",p_equ_setting->Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32);
				sprintf(s3, "p=%d no Meth",loop_port+1);
				input_cfg_ini_err_ccd_sub(ST_SETTING_ERROR_FLAG, &s1[0], &s2[0], &s3[0], 1, 0, 0);
				*p_param_ID = 22;
				return FALSE;
			}
		}
		bit_map = bit_map * 4;
	}
#endif



    return TRUE;
}

int32 read_setting_from_flash(uint32 flash_sector_ID, uint32 *p_ret_val)
{
    uint32 cal_sum;
    uint32 setting_len;

    if (read_param_flash(flash_sector_ID, (uint8 *)&Equ_all_Setting, sizeof(Equ_all_Setting)) < 0)
    {
        *p_ret_val = 1;
        return FALSE;
    }
    // 检查定值区是否正确
    if (Equ_all_Setting.cfg_flag != SETTING_CFG_FLAG)
    {
        *p_ret_val = 2;
        return FALSE;
    }
	if(Equ_all_Setting.Must_cpu_Settbl.setting_number!=RT_SETTING_ITEM_NUMBER)
	{
		*p_ret_val = 3;
        return FALSE;

	}
    setting_len = (sizeof(Equ_all_Setting) / 4) - 1;
    cal_sum     = sys_CalcCheckSum_32((uint32 *)&Equ_all_Setting, setting_len);
    if (cal_sum != Equ_all_Setting.sum)
    {
        *p_ret_val = 4;
        return FALSE;
    }
    return TRUE;
}

// 界面下发新定值成功后，对装置各个参数进行更新

void refresh_equ_setting_app(void)
{
#if ((defined GOOSEPUB_FUNC_RUN)||(defined ETH_MONITOR_SV_PUB_FUNC_RUN))
    uint32                   loop_i;
	uint32					 tmp_uint32;
#endif

#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN
	EACH_SEND_IEC61850_92_CFG_STRUCT		*p_each_iec61850_92_cfg_dest;
	IEC61850_Frame_STRUCT	*p_frame;
#endif
  
#ifdef	GOOSEPUB_FUNC_RUN
    tGoosePubCfg            *pGoosePub;
	
    tmp_uint32 =Equ_all_Setting.Must_cpu_Settbl.Settings[SET_GOOSEPUB_PORT].setting_value.Value_uint32;  // 从Bit0-A开始，1个网口占据2个bit，不包含内网

//从定值获得GoosePub的发布网口
    for (loop_i = 0; loop_i < all_ccd_GoosePub_inf.GoosePub_number; loop_i++)
    {		
		pGoosePub           = &pii_goosePub[loop_i];
        pGoosePub->nEthMask = tmp_uint32;       
    }
#endif


#ifdef	ETH_MONITOR_SV_PUB_FUNC_RUN

//从定值中获得SVPub的发送端口
    for (loop_i = 0; loop_i < all_ccd_SVPub_inf.SVPub_number; loop_i++)
    {
		p_each_iec61850_92_cfg_dest =&all_send_IEC61850_92_cfg.each_IEC61850_92_cfg[loop_i];	       
	
		tmp_uint32 =Equ_all_Setting.Must_cpu_Settbl.Settings[SET_SVPUB_PORT].setting_value.Value_uint32;  // 从Bit0-A开始，1个网口占据2个bit，不包含内网
		p_each_iec61850_92_cfg_dest->eth_send_mask= tmp_uint32;

		p_frame =&all_send_IEC92_buff.each_iec61850_sv_send[loop_i];
//填写以太网发送网口掩码	
		p_frame->eth_send_mask = tmp_uint32;
    }

#endif
 

    init_Equ_Run_Inf_DB_lib_prog();

    return;
}

bool is_bit_match(uint32_t value,
                  const uint32_t *bit_mask_array,
                  uint32_t array_size)
{
    uint32_t i;

    if ((bit_mask_array == NULL) || (array_size == 0U))
    {
        return false;
    }

    for (i = 0U; i < array_size; i++)
    {
        if ((value & bit_mask_array[i]) != 0U)
        {
            return true;
        }
    }

    return false;
}