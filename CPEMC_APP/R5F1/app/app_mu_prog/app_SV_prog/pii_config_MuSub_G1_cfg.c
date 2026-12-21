#include <stdio.h>
#include <string.h>
#include "../../app_common_prog/must_all_include.h"


#if	((defined AD_SAMP_FUNC_RUN)||(defined FT3_SUB_FUNC_RUN) || (defined GETH_SV_PUB_FUNC_RUN))

const int8 MU_AC_LIB_XUHAO_NAME_DEF[MAX_MU_AC_LIB_NAME_NUMBER][MU_LIB_XUHAO_NAME_NUMBER]={
//			  1				 2			3			4			5			6			  7	          8           9             10		   11	
			"AC_1UB_A1","AC_1UB_A2","AC_1UB_B1","AC_1UB_B2","AC_1UB_C1","AC_1UB_C2",  "AC_1UC_A", "AC_1UC_B", "AC_1UC_C", "AC_1U0_1" , "AC_1U0_2" , //1~11
		    "AC_2UB_A1","AC_2UB_A2","AC_2UB_B1","AC_2UB_B2","AC_2UB_C1","AC_2UB_C2",  "AC_2UC_A", "AC_2UC_B", "AC_2UC_C", "AC_2U0_1" , "AC_2U0_2" , //12~22
		    "AC_3UB_A1","AC_3UB_A2","AC_3UB_B1","AC_3UB_B2","AC_3UB_C1","AC_3UB_C2",  "AC_3UC_A", "AC_3UC_B", "AC_3UC_C", "AC_3U0_1" , "AC_3U0_2" ,  //23~33
		    "AC_4UB_A1","AC_4UB_A2","AC_4UB_B1","AC_4UB_B2","AC_4UB_C1","AC_4UB_C2",  "AC_4UC_A", "AC_4UC_B", "AC_4UC_C", "AC_4U0_1" , "AC_4U0_2" , //34~44
		    "AC_LUB_A1","AC_LUB_A2","AC_LUB_B1","AC_LUB_B2","AC_LUB_C1","AC_LUB_C2",  "AC_LUC_A", "AC_LUC_B", "AC_LUC_C", "AC_LU0_1" , "AC_LU0_2" , //45~55
		    "AC_U_SG01","AC_U_SG02","AC_U_SG03","AC_U_SG04","AC_U_SG05","AC_U_SG06", "AC_U_SG07","AC_U_SG08","AC_U_SG09","AC_U_SG10" ,"AC_U_SG11",	//56~66	
		    "AC_U_SG12","AC_U_SG13","AC_U_SG14","AC_U_SG15","AC_U_SG16","AC_U_SG17", "AC_U_SG18","AC_U_SG19","AC_U_SG20","AC_U_SG21" ,"AC_U_SG22",	//67~77	
		    "AC_U_SG23","AC_U_SG24","AC_U_SG25","AC_U_SG26","AC_U_SG27","AC_U_SG28", "AC_U_SG29","AC_U_SG30","AC_U_SG31","AC_U_SG32" ,"AC_U_SG33",	//78~88	
			"BAK89","BAK90",																															//89~90
		    "AC_1IB_A1","AC_1IB_A2","AC_1IB_B1","AC_1IB_B2","AC_1IB_C1","AC_1IB_C2", "AC_1IC_A" , "AC_1IC_B","AC_1IC_C",  "AC_1I0_1",  "AC_1I0_2",		//91~101
		    "AC_2IB_A1","AC_2IB_A2","AC_2IB_B1","AC_2IB_B2","AC_2IB_C1","AC_2IB_C2", "AC_2IC_A" , "AC_2IC_B","AC_2IC_C",  "AC_2I0_1",  "AC_2I0_2",		//102~112
		    "AC_3IB_A1","AC_3IB_A2","AC_3IB_B1","AC_3IB_B2","AC_3IB_C1","AC_3IB_C2", "AC_3IC_A" , "AC_3IC_B","AC_3IC_C",  "AC_3I0_1",  "AC_3I0_2",		//113~123	
		    "AC_4IB_A1","AC_4IB_A2","AC_4IB_B1","AC_4IB_B2","AC_4IB_C1","AC_4IB_C2", "AC_4IC_A" , "AC_4IC_B","AC_4IC_C",  "AC_4I0_1",  "AC_4I0_2",		//124~134    
		    "AC_5IB_A1","AC_5IB_A2","AC_5IB_B1","AC_5IB_B2","AC_5IB_C1","AC_5IB_C2", "AC_5IC_A" , "AC_5IC_B","AC_5IC_C",  "AC_5I0_1",  "AC_5I0_2",		//135~145    
		    "AC_6IB_A1","AC_6IB_A2","AC_6IB_B1","AC_6IB_B2","AC_6IB_C1","AC_6IB_C2", "AC_6IC_A" , "AC_6IC_B","AC_6IC_C",  "AC_6I0_1",  "AC_6I0_2",		//146~156   
		    "AC_7IB_A1","AC_7IB_A2","AC_7IB_B1","AC_7IB_B2","AC_7IB_C1","AC_7IB_C2", "AC_7IC_A" , "AC_7IC_B","AC_7IC_C",  "AC_7I0_1",  "AC_7I0_2",		//157~167    
		    "AC_8IB_A1","AC_8IB_A2","AC_8IB_B1","AC_8IB_B2","AC_8IB_C1","AC_8IB_C2", "AC_8IC_A" , "AC_8IC_B","AC_8IC_C",  "AC_8I0_1",  "AC_8I0_2",		//168~178   
		    "AC_I_SG01","AC_I_SG02","AC_I_SG03","AC_I_SG04","AC_I_SG05","AC_I_SG06", "AC_I_SG07","AC_I_SG08","AC_I_SG09", "AC_I_SG10" ,"AC_I_SG11",		//179~189	
		    "AC_I_SG12","AC_I_SG13","AC_I_SG14","AC_I_SG15","AC_I_SG16","AC_I_SG17", "AC_I_SG18","AC_I_SG19","AC_I_SG20", "AC_I_SG21" ,"AC_I_SG22",		//190~200	
		    "AC_I_SG23","AC_I_SG24","AC_I_SG25","AC_I_SG26","AC_I_SG27","AC_I_SG28", "AC_I_SG29","AC_I_SG30","AC_I_SG31", "AC_I_SG32" ,"AC_I_SG33",		//201~211	
		    "AC_I_SG34","AC_I_SG35","AC_I_SG36","AC_I_SG37","AC_I_SG38","AC_I_SG39", "AC_I_SG40","AC_I_SG41","AC_I_SG42", "AC_I_SG43" ,"AC_I_SG44",		//212~222	
		    "AC_I_SG45","AC_I_SG46","AC_I_SG47","AC_I_SG48","AC_I_SG49","AC_I_SG50", "AC_I_SG51","AC_I_SG52","AC_I_SG53", "AC_I_SG54" ,"AC_I_SG55",		//223~233	

};

const int8 MU_DC_LIB_XUHAO_NAME_DEF[MAX_MU_DC_LIB_NAME_NUMBER][MU_LIB_XUHAO_NAME_NUMBER]={		   
		   "DC_U_SG001" ,"DC_U_SG002" ,"DC_U_SG003" ,"DC_U_SG004" ,"DC_U_SG005" ,"DC_U_SG006" ,"DC_U_SG007" ,"DC_U_SG008" ,"DC_U_SG009" ,"DC_U_SG010",  //1~10
		   "DC_U_SG011" ,"DC_U_SG012" ,"DC_U_SG013" ,"DC_U_SG014" ,"DC_U_SG015" ,"DC_U_SG016" ,"DC_U_SG017" ,"DC_U_SG018" ,"DC_U_SG019" ,"DC_U_SG020" , //11~20
		   "DC_U_SG021" ,"DC_U_SG022" ,"DC_U_SG023" ,"DC_U_SG024" ,"DC_U_SG025" ,"DC_U_SG026" ,"DC_U_SG027" ,"DC_U_SG028" ,"DC_U_SG029" ,"DC_U_SG030" , //21~30
		   "DC_U_SG031" ,"DC_U_SG032" ,"DC_U_SG033" ,"DC_U_SG034" ,"DC_U_SG035" ,"DC_U_SG036" ,"DC_U_SG037" ,"DC_U_SG038" ,"DC_U_SG039" ,"DC_U_SG040" , //31~40
		   "DC_U_SG041" ,"DC_U_SG042" ,"DC_U_SG043" ,"DC_U_SG044" ,"DC_U_SG045" ,"DC_U_SG046" ,"DC_U_SG047" ,"DC_U_SG048" ,"DC_U_SG049" ,"DC_U_SG050" , //41~50
		   "DC_U_SG051" ,"DC_U_SG052" ,"DC_U_SG053" ,"DC_U_SG054" ,"DC_U_SG055" ,"DC_U_SG056" ,"DC_U_SG057" ,"DC_U_SG058" ,"DC_U_SG059" ,"DC_U_SG060" , //51~60
		   "DC_U_SG061" ,"DC_U_SG062" ,"DC_U_SG063" ,"DC_U_SG064" ,"DC_U_SG065" ,"DC_U_SG066" ,"DC_U_SG067" ,"DC_U_SG068" ,"DC_U_SG069" ,"DC_U_SG070" , //61~70
		   "DC_U_SG071" ,"DC_U_SG072" ,"DC_U_SG073" ,"DC_U_SG074" ,"DC_U_SG075" ,"DC_U_SG076" ,"DC_U_SG077" ,"DC_U_SG078" ,"DC_U_SG079" ,"DC_U_SG080" , //71~80

		   "DC_I_SG001" ,"DC_I_SG002" ,"DC_I_SG003" ,"DC_I_SG004" ,"DC_I_SG005" ,"DC_I_SG006" ,"DC_I_SG007" ,"DC_I_SG008" ,"DC_I_SG009" ,"DC_I_SG010"  ,//81~90
		   "DC_I_SG011" ,"DC_I_SG012" ,"DC_I_SG013" ,"DC_I_SG014" ,"DC_I_SG015" ,"DC_I_SG016" ,"DC_I_SG017" ,"DC_I_SG018" ,"DC_I_SG019" ,"DC_I_SG020"  ,//91~100
		   "DC_I_SG021" ,"DC_I_SG022" ,"DC_I_SG023" ,"DC_I_SG024" ,"DC_I_SG025" ,"DC_I_SG026" ,"DC_I_SG027" ,"DC_I_SG028" ,"DC_I_SG029" ,"DC_I_SG030"  ,//101~110
		   "DC_I_SG031" ,"DC_I_SG032" ,"DC_I_SG033" ,"DC_I_SG034" ,"DC_I_SG035" ,"DC_I_SG036" ,"DC_I_SG037" ,"DC_I_SG038" ,"DC_I_SG039" ,"DC_I_SG040"  ,//111~120
		   "DC_I_SG041" ,"DC_I_SG042" ,"DC_I_SG043" ,"DC_I_SG044" ,"DC_I_SG045" ,"DC_I_SG046" ,"DC_I_SG047" ,"DC_I_SG048" ,"DC_I_SG049" ,"DC_I_SG050"  ,//121~130
		   "DC_I_SG051" ,"DC_I_SG052" ,"DC_I_SG053" ,"DC_I_SG054" ,"DC_I_SG055" ,"DC_I_SG056" ,"DC_I_SG057" ,"DC_I_SG058" ,"DC_I_SG059" ,"DC_I_SG060"  ,//131~140
		   "DC_I_SG061" ,"DC_I_SG062" ,"DC_I_SG063" ,"DC_I_SG064" ,"DC_I_SG065" ,"DC_I_SG066" ,"DC_I_SG067" ,"DC_I_SG068" ,"DC_I_SG069" ,"DC_I_SG070"  ,//141~150
		   "DC_I_SG071" ,"DC_I_SG072" ,"DC_I_SG073" ,"DC_I_SG074" ,"DC_I_SG075" ,"DC_I_SG076" ,"DC_I_SG077" ,"DC_I_SG078" ,"DC_I_SG079" ,"DC_I_SG080"  ,//151~160
		   "DC_I_SG081" ,"DC_I_SG082" ,"DC_I_SG083" ,"DC_I_SG084" ,"DC_I_SG085" ,"DC_I_SG086" ,"DC_I_SG087" ,"DC_I_SG088" ,"DC_I_SG089" ,"DC_I_SG090"  ,//161~170
		   "DC_I_SG091" ,"DC_I_SG092" ,"DC_I_SG093" ,"DC_I_SG094" ,"DC_I_SG095" ,"DC_I_SG096" ,"DC_I_SG097" ,"DC_I_SG098" ,"DC_I_SG099" ,"DC_I_SG100" , //171~180
		   "DC_I_SG101" ,"DC_I_SG102" ,"DC_I_SG103" ,"DC_I_SG104" ,"DC_I_SG105" ,"DC_I_SG106" ,"DC_I_SG107" ,"DC_I_SG108" ,"DC_I_SG109" ,"DC_I_SG110"  ,//181~190

};

/* FT3Sub配置条目名映射表：数组下标=Uart_ID-1，存G1.cfg中实际条目名(MU_FT3Sub%d_Inf)，
 * 解析MU_FT3Sub%d_Inf条目时写入；下发失败上报时查表显示用户实际写的那行。 */
int8 ft3sub_cfg_entry_name[MAX_FT3_PORT_NUMBER][24];

const int8 MU_TDELAY_LIB_XUHAO_NAME_DEF[MU_LIB_XUHAO_NAME_NUMBER]={
	"T_Delay"

};

ALL_CFG_MU_LIB_SUB_NAME_STRUCT	all_cfg_mu_lib_sub_name;

int8 cmp_mu_sub_lib_string(int8 *p_lib_name_int8, EACH_NAME_LIB_CFG_STRUCT	**p_each_name_lib_cfg);
int8 read_G1_cfg_mu_AD_lib(void);
int8 input_src_AD_SvFrameCfg_from_name_lib(void);
int8 read_G1_cfg_mu_SVPub_Bak_lib(void);
int8 read_G1_cfg_mu_FT3Sub_lib(void);
int8 read_G1_cfg_mu_FT3Pub_lib(void);
int8 input_src_FT3_Sub_SvFrameCfg_from_name_lib(void);
int8 input_src_FT3_Pub_SvFrameCfg_from_name_lib(void);


//读G1.cfg的MU的AD和FT3输入、输出库内容
//[MU_AD_Lib]  --为AD库函数
int8 read_G1_cfg_mu_Sub_lib_main(void)
{
int8	ret_val;

	memset(&all_Src_SV_cfg,0,sizeof(all_Src_SV_cfg));
	memset(&all_cfg_mu_lib_sub_name , 0,sizeof(all_cfg_mu_lib_sub_name));

	ret_val = TRUE;

//读SVPub的备用通道
	if(read_G1_cfg_mu_SVPub_Bak_lib()==FALSE){			
		ret_val =FALSE;
	}

#ifdef	AD_SAMP_FUNC_RUN
	if(read_G1_cfg_mu_AD_lib()==FALSE){						//读AD来源信息
		ret_val =FALSE;
	}
#endif

#ifdef	FT3_SUB_FUNC_RUN
	if(read_G1_cfg_mu_FT3Sub_lib()==FALSE){					//FT3订阅来源信息
		ret_val =FALSE;
	}
#endif

#ifdef	FT3_PUB_FUNC_RUN
	if(read_G1_cfg_mu_FT3Pub_lib()==FALSE){					//FT3发布来源信息
		ret_val =FALSE;
	}
#endif
	
//从测点库信息填入到原始来源库
#ifdef	AD_SAMP_FUNC_RUN
	if(input_src_AD_SvFrameCfg_from_name_lib()==FALSE){				//从测点名称库的短地址、一次值填入到原始来源库的短地址、一次值
		ret_val =FALSE;
	}
#endif

#ifdef	FT3_SUB_FUNC_RUN
	if(input_src_FT3_Sub_SvFrameCfg_from_name_lib()==FALSE){				//从测点名称库的短地址、一次值填入到原始来源库的短地址、一次值
		ret_val =FALSE;
	}
	else{
		init_FT3Sub_main_prog();												//向驱动配置FT3Sub的串口信息
	}
#endif

#ifdef	FT3_PUB_FUNC_RUN
	if(input_src_FT3_Pub_SvFrameCfg_from_name_lib()==FALSE){
		ret_val =FALSE;
	}
#endif
	return ret_val;
}


#ifdef	AD_SAMP_FUNC_RUN
//读AD输入库测点定义[MU_AD_Lib]	
int8 read_G1_cfg_mu_AD_lib(void)
{
char *str;
char * p;
char split = ',';
char s1[32];
char s2[32];
char s3[32];
int8	string_code[MU_LIB_XUHAO_NAME_NUMBER+1];
int32 i,len;
int32	loop_code;
uint32	lib_def_number;
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;
int32	sub_road_ID;
int32	sub_group_ID;
uint32	loop_road;
int8	ret_val;
float32	first_rated_value;



	sprintf(s1, "MU_AD_Lib");

//读AD的输入配置
	sprintf(s2, "MU_AD_lib_Num");									//输入通道个数
	str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
	if(str!=0){
		p = (char *)ini_splitStr(str, split, 0, &len);
		if(p) {
			lib_def_number=ini_str2hex(p);									
		}
		else{
			sprintf(s3,"Not Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
			return	FALSE;
		}
	}
	else{
		sprintf(s3,"Not Found2");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
		return	FALSE;
	}
	for(loop_road=0;loop_road<lib_def_number;loop_road++){
		sprintf(s2, "MU_AD_%d",loop_road+1);
		str = (char *)ini_GetVarStr(s1, s2, &i);
		if(str!=0){
//获得库号,及测点名称
			p = (char *)ini_splitStr(str, split, 3, &len);
			if(p) {
				if(len>=MU_LIB_XUHAO_NAME_NUMBER){
					sprintf(s3,"code len=%d>15",len);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
					return	FALSE;
				}
				for(loop_code=0;loop_code<len;loop_code++){
					string_code[loop_code]=p[loop_code];
				}
				string_code[loop_code]=0;	
				ret_val = cmp_mu_sub_lib_string(&string_code[0],&p_each_name_lib_cfg);									//获得SV的库号
				if( ret_val== FALSE){							//字符串没有找到
					sprintf(s3,"lib No Found1");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
					return	FALSE;
				}
				if(p_each_name_lib_cfg->cfg_flag==SWITCH_ON){
					sprintf(s3,"occupied");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);					
					return FALSE;
				}
			}
			else{
				sprintf(s3,"lib No Found2");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
				return	FALSE;
			}

			
//额定码值对应于一次值
			p = (char *)ini_splitStr(str, split, 2, &len);
			if(p) {
				first_rated_value=ini_str2float(p);				//浮点数，单位为V、A，交流电压为线电压
				if((first_rated_value<0.99f)||(first_rated_value>1000001.0f))				//考虑最大电压等级1000KV，最小1.0V
				{
					sprintf(s3,"U=%5.1f Over",first_rated_value);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
					return	FALSE;
				}
			}
			else{
				sprintf(s3,"rated value No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
				return	FALSE;
			}

//获取AD序号
			p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				sub_group_ID=ini_str2hex(p);
				if(sub_group_ID==0xff){
					p_each_name_lib_cfg->cfg_flag=SWITCH_ON;
					memset(&p_each_name_lib_cfg->ccd_sAddr,0xff,sizeof(p_each_name_lib_cfg->ccd_sAddr));
					continue;
				}
				if((sub_group_ID<=0)||(sub_group_ID>AD7606_CHIP_NUMBER)){			//组不对
					sprintf(s3,"Group=%XH err",sub_group_ID);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}					
			}
			else{
				sprintf(s3,"lib No Found2");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}
//获取通道序号
			p = (char *)ini_splitStr(str, split, 1, &len);
			if(p) {
				sub_road_ID=ini_str2hex(p);
				if(sub_road_ID==0xff){
					p_each_name_lib_cfg->cfg_flag=SWITCH_ON;
					memset(&p_each_name_lib_cfg->ccd_sAddr,0xff,sizeof(p_each_name_lib_cfg->ccd_sAddr));
					continue;
				}
				if((sub_road_ID<=0)||(sub_road_ID>AD7606_ROAD_NUMBER_EACHCHIP)){
					sprintf(s3,"Road=%XH err",sub_road_ID);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
					return	FALSE;
				}
				p_each_name_lib_cfg->cfg_flag=SWITCH_ON;
				p_each_name_lib_cfg->first_rated_value=first_rated_value;						//额定码值对应的一次值
				p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type=AD_SAMP_A_TYPE;					//插件类型
				p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID = sub_group_ID-1;							//组号
				p_each_name_lib_cfg->ccd_sAddr.C_Road_ID = sub_road_ID-1;							//通道号
				p_each_name_lib_cfg->ccd_sAddr.D_member_ID= VAL_D_MEMBER;							//数值
				p_each_name_lib_cfg->ccd_sAddr.E_GoDataType = TP_INT32_TYPE_E_DATA_TYPE;			//数据类型
				p_each_name_lib_cfg->ccd_sAddr.F_Yaban_ID =0;										//牙板
				p_each_name_lib_cfg->ccd_sAddr.G_Bak =0;					  
			}
			else{
				sprintf(s3,"lib No Found2");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
				return	FALSE;
			}
		}
		else{				
			sprintf(s3,"lib No Found2");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
			return	FALSE;
		}
	}
	return TRUE;
}
#endif


//读MUSV_Pub_Bak_lib测点定义[MU_SVPub_Bak_Lib]	
int8 read_G1_cfg_mu_SVPub_Bak_lib(void)
{
char *str;
char * p;
char split = ',';
char s1[32];
char s2[32];
char s3[32];
int8	string_code[MU_LIB_XUHAO_NAME_NUMBER+1];
int32 i,len;
uint32	SVPub_Bak_number;
uint32	loop_road;
int32	loop_code;
int32	ret_val;
uint32	temp_uint32;
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;



	sprintf(s1, "MU_SVPub_Cfg");
//读备用通道个数
	sprintf(s2, "SVPub_Bak_num");								//个数
	str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
	if(str!=0){
		p = (char *)ini_splitStr(str, split, 0, &len);
		if(p) {
			SVPub_Bak_number=ini_str2hex(p);				
		}
		else{
			sprintf(s3,"Not Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
			return	FALSE;
		}
	}
	else{
		sprintf(s3,"Not Found2");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
		return	FALSE;
	}
	
	for(loop_road =0;loop_road<SVPub_Bak_number;loop_road++){
		sprintf(s2, "SVPub_Bak_%d",loop_road + 1);
		str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
		if(str!=0){
			p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				if(len>=MU_LIB_XUHAO_NAME_NUMBER){
					sprintf(s3,"code len=%d>15",len);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
					return	FALSE;
				}
				for(loop_code=0;loop_code<len;loop_code++){
					string_code[loop_code]=p[loop_code];
				}
				string_code[loop_code]=0;	
				ret_val = cmp_mu_sub_lib_string(&string_code[0],&p_each_name_lib_cfg);									//获得SV的库号
				if( ret_val== FALSE){							//字符串没有找到
					sprintf(s3,"lib No Found1");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
					return	FALSE;
				}
				if(p_each_name_lib_cfg->cfg_flag==SWITCH_ON){
					sprintf(s3,"occupied");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);					
					return FALSE;
				}
				p_each_name_lib_cfg->cfg_flag=SWITCH_ON;
				p_each_name_lib_cfg->first_rated_value=1.0f;						//额定码值对应的一次值
				p_each_name_lib_cfg->rated_code=1.0f;										//额定码值
				p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type=0xff;				//插件类型
				p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID = 0xff;							//串口序号从0开始
				p_each_name_lib_cfg->ccd_sAddr.C_Road_ID = 0xff;							//报文通道序号
				p_each_name_lib_cfg->ccd_sAddr.D_member_ID= 0xff;							//数值
				p_each_name_lib_cfg->ccd_sAddr.E_GoDataType = 0xff;							//数据类型
				p_each_name_lib_cfg->ccd_sAddr.F_Yaban_ID =0;										//牙板
				p_each_name_lib_cfg->ccd_sAddr.G_Bak =0;
			}
			else{
				sprintf(s3,"lib No Found1");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
				return	FALSE;
			}
		}
		else
		{
			sprintf(s3,"lib No Found2");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
			return	FALSE;
		}
	}

//读千兆网发送速率
	for(loop_road=0;loop_road<MAX_GETH_PORT_NUMBER;loop_road++)
	{
		sprintf(s2, "Geth_SVPub_Rated");
		str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
		if(str!=0){
			p = (char *)ini_splitStr(str, split, loop_road, &len);
			if(p) {
				temp_uint32=ini_str2hex(p);
				if((temp_uint32!=0)&&(temp_uint32!=1)&&(temp_uint32!=2)&&(temp_uint32!=10))
				{
					sprintf(s3,"v=%d!=0,1,2,10",temp_uint32);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],loop_road+1,0,0);
					return	FALSE;	
				}
				all_ccd_SVPub_inf.Geth_SVPub_rated[loop_road]=temp_uint32;
			}
			else
			{
				sprintf(s3,"No Found1");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],loop_road+1,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"No Found2");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],loop_road+1,0,0);
			return	FALSE;
		}		
	}

	return TRUE;
}

#ifdef	FT3_SUB_FUNC_RUN
//检查FT3Sub的库序号是否已定义
int8 check_FT3Sub_Type_lib(int32 FT3Sub_lib_ID)
{
	if(FT3Sub_lib_ID==FT3SUB_TYPE_LIB_NANRUI_24BIT_1ROAD_100K_20M){			//LS板100K24Bit1相规约，数据速率为20M
		return TRUE;
	}

	if(FT3Sub_lib_ID==FT3SUB_TYPE_LIB_NANRUI_24BIT_4ROAD_100K_20M){			//南瑞继保100K24Bit的4通道规约，数据速率为20M
		return TRUE;
	}
/*
	if(FT3Sub_lib_ID==FT3SUB_TYPE_LIB_YONGCHEN_24BIT_4ROAD_100K_20M){			//长沙永成100K24Bit的4通道相规约，数据速率为20M
		return TRUE;
	}

	if(FT3Sub_lib_ID==FT3SUB_TYPE_LIB_GD_282_THREE_PHASE_U_I_4K_5M){		//国标三相电压、电流规约
		return TRUE;
	}
	if(FT3Sub_lib_ID==FT3SUB_TYPE_LIB_GD_282_ONE_PHASE_U_I_4K_5M){			//国标单相电压、电流规约
		return TRUE;
	}
*/
	return FALSE;
}



//读FT3Sub订阅库测点定义[MU_FT3Sub_Lib]	
int8 read_G1_cfg_mu_FT3Sub_lib(void)
{
char *str;
char * p;
char split = ',';
char s1[32];
char s2[32];
char s3[32];
int8	string_code[MU_LIB_XUHAO_NAME_NUMBER+1];
int32 i,len;
int32	loop_code;
uint32	FT3Sub_number;
uint32	FT3_road_number;
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;
FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Sub_samp_frame_cfg;
uint32	loop_road;
uint32	loop_uart;
int8	ret_val;
float32	first_rated_value;
int32	temp_int32;
uint32	temp_uint32;
int32	Uart_ID;
int32	Road_ID;
int32	rated_code;
int16	zero_code;




	sprintf(s1, "MU_FT3Sub_Lib");
//读FT3Sub类型个数
	sprintf(s2, "MU_FT3Sub_Num");								//FT3Sub类型个数
	str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
	if(str!=0){
		p = (char *)ini_splitStr(str, split, 0, &len);
		if(p) {
			FT3Sub_number=ini_str2hex(p);	
			if(FT3Sub_number>MAX_FT3_PORT_NUMBER){
				sprintf(s3,"FT3_Num=%d>16",FT3Sub_number);
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"Not Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
			return	FALSE;
		}
	}
	else{
		sprintf(s3,"Not Found2");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
		return	FALSE;
	}
	
	for(loop_uart =0;loop_uart<FT3Sub_number;loop_uart++){
		sprintf(s2, "MU_FT3Sub%d_Inf",loop_uart + 1);
		str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
		if(str!=0){
//读串口序号
			p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				Uart_ID=ini_str2hex(p);	
				if((Uart_ID<1)||(Uart_ID>MAX_FT3_PORT_NUMBER)){
					sprintf(s3,"Uart=%d<1or>16",Uart_ID);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
					return	FALSE;
				}

			}
			else{
				sprintf(s3,"Uart_ID Not Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
			Uart_ID =Uart_ID -1;
			/* 记录数组下标(Uart_ID-1)对应的实际cfg条目名，供下发失败上报定位使用 */
			sprintf((char *)&ft3sub_cfg_entry_name[Uart_ID][0], "MU_FT3Sub%d_Inf",loop_uart + 1);
			p_FT3Sub_samp_frame_cfg=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[Uart_ID];
			if(p_FT3Sub_samp_frame_cfg->cfgFlag==SWITCH_ON){
				sprintf(s3,"Port_ID=%d def",Uart_ID+1);
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
			p_FT3Sub_samp_frame_cfg->FT3_Type=SV_FT3_SUB_FLAG;
			all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[Uart_ID].cfg_flag=SWITCH_ON;
			all_comm_state_monitor_inf.base.FT3_comm_state_monitor_inf[Uart_ID].FT3_type=SV_FT3_SUB_FLAG;

//FT3报文类型
			p = (char *)ini_splitStr(str, split, 1, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				if(check_FT3Sub_Type_lib(temp_int32)==FALSE){		//检查FT3Sub接收库是否满足要求
					sprintf(s3,"Lib_ID=%d Err",temp_int32);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}
				p_FT3Sub_samp_frame_cfg->FT3_Sub_Type_Lib_ID=temp_int32;
			}
			else{
				sprintf(s3,"Type No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}
//设备号FT3_Sub_Appid
			p = (char *)ini_splitStr(str, split, 2, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				if(temp_int32>0xf0)
				{
					temp_int32 =0xffff;
				}
				p_FT3Sub_samp_frame_cfg->FT3_Sub_Appid=temp_int32;
			}
			else{
				sprintf(s3,"Appid No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}


//延时时间(1us)0xFFFF从报文获取
			p = (char *)ini_splitStr(str, split, 3, &len);
			if(p) {
				temp_uint32=ini_str2hex(p);	
				p_FT3Sub_samp_frame_cfg->FT3_Sub_delay_us=temp_uint32;
				p_FT3Sub_samp_frame_cfg->FT3_Sub_delay_FPGA_clk=temp_uint32*FPGA_FREQ_MHZ;	//转换为FPGA的Clk数
			}
			else{
				sprintf(s3,"Delay No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
				return	FALSE;
			}
//抽点
			p = (char *)ini_splitStr(str, split, 4, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				p_FT3Sub_samp_frame_cfg->FT3_Sub_Extract_point_number=temp_int32;
			}
			else{
				sprintf(s3,"Ext No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
				return	FALSE;
			}
//电平取反(1-取反)
			p = (char *)ini_splitStr(str, split, 5, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				p_FT3Sub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag=temp_int32;
			}
			else{
				sprintf(s3,"Rev No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"Not Found2");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
			return	FALSE;
		}
//读通道个数
		sprintf(s2, "MU_FT3Sub%d_Road_Num",loop_uart + 1);
		str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
		if(str!=0){
			p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				FT3_road_number=ini_str2hex(p);	
				if(FT3_road_number>MAX_FT3_SUB_ROAD_NUMBER){
					sprintf(s3,"Road=%d>%d",FT3_road_number,MAX_FT3_SUB_ROAD_NUMBER);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
					return	FALSE;
				}
			}
			else{
				sprintf(s3,"Road Num Not Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
		}
		for(loop_road=0;loop_road<FT3_road_number;loop_road++){
//每个通道信息
			sprintf(s2, "MU_FT3Sub%d_%d",loop_uart + 1,loop_road + 1);
			str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
			if(str!=0){
//获得库号,及测点名称
				p = (char *)ini_splitStr(str, split, 4, &len);
				if(p) {
					if(len>=MU_LIB_XUHAO_NAME_NUMBER){
						sprintf(s3,"code len=%d>15",len);
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
						return	FALSE;
					}
					for(loop_code=0;loop_code<len;loop_code++){
						string_code[loop_code]=p[loop_code];
					}
					string_code[loop_code]=0;	
					ret_val = cmp_mu_sub_lib_string(&string_code[0],&p_each_name_lib_cfg);									//获得SV的库号
					if( ret_val== FALSE){							//字符串没有找到
						sprintf(s3,"lib No Found1");
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
						return	FALSE;
					}
					if(p_each_name_lib_cfg->cfg_flag==SWITCH_ON){
						sprintf(s3,"occupied");
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);					
						return FALSE;
					}
				}
				else{
					sprintf(s3,"lib No Found2");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
					return	FALSE;
				}
//通道序号
				p = (char *)ini_splitStr(str, split, 0, &len);
				if(p) {
					Road_ID=ini_str2hex(p);	
					if((Road_ID<1)||(Road_ID>MAX_FT3_SUB_ROAD_NUMBER)){
						sprintf(s3,"Road_ID=%d<1or>8",Road_ID);
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
						return	FALSE;
					}
				}
				else{
					sprintf(s3,"Road_ID No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
					return	FALSE;
				}
				Road_ID = Road_ID -1;
//零漂
				p = (char *)ini_splitStr(str, split, 1, &len);
				if(p) {
					zero_code=ini_str_2_signed_int(p);				//有正负号			
				}
				else{
					sprintf(s3,"zero_code No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}

//额定码值
				p = (char *)ini_splitStr(str, split, 2, &len);
				if(p) {
					rated_code=ini_str2hex(p);						
				}
				else{
					sprintf(s3,"rated_code No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}
				
//额定码值对应于一次值
				p = (char *)ini_splitStr(str, split, 3, &len);
				if(p) {
					first_rated_value=ini_str2float(p);				//浮点数，单位为V、A，交流电压为线电压	
					if((first_rated_value<0.99f)||(first_rated_value>1000001.0f))				//考虑最大电压等级1000KV，最小1.0V
					{
						sprintf(s3,"U=%5.1f Over",first_rated_value);
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
						return	FALSE;
					}
				}
				else{
					sprintf(s3,"rated value No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
					return	FALSE;
				}

				p_each_name_lib_cfg->cfg_flag=SWITCH_ON;
				p_each_name_lib_cfg->zero_code =zero_code;
				p_each_name_lib_cfg->first_rated_value=first_rated_value;						//额定码值对应的一次值
				p_each_name_lib_cfg->rated_code=rated_code;										//额定码值
				p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type=FT3_SUB_SAMP_A_TYPE;				//插件类型
				p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID = Uart_ID;							//串口序号从0开始
				p_each_name_lib_cfg->ccd_sAddr.C_Road_ID = Road_ID;							//报文通道序号
				p_each_name_lib_cfg->ccd_sAddr.D_member_ID= VAL_D_MEMBER;							//数值
				p_each_name_lib_cfg->ccd_sAddr.E_GoDataType = TP_INT32_TYPE_E_DATA_TYPE;			//数据类型
				p_each_name_lib_cfg->ccd_sAddr.F_Yaban_ID =0;										//牙板
				p_each_name_lib_cfg->ccd_sAddr.G_Bak =0;					  				
			}
			else{				
				sprintf(s3,"lib No Found2");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
				return	FALSE;
			}
		}
		p_FT3Sub_samp_frame_cfg->cfgFlag=SWITCH_ON;
	}

	return TRUE;
}
#endif

#ifdef	FT3_PUB_FUNC_RUN
//检查FT3Sub的库序号是否已定义
int8 check_FT3Pub_Type_lib(int32 FT3Pub_lib_ID)
{
	if(FT3Pub_lib_ID==FT3SUB_TYPE_LIB_NANRUI_24BIT_3ROAD_100K_20M){			//南瑞继保50K24Bit三相规约，数据速率为20M
		return TRUE;
	}
	return FALSE;
}


//读FT3Pub发布库测点定义[MU_FT3Pub_Lib]	
int8 read_G1_cfg_mu_FT3Pub_lib(void)
{
char *str;
char * p;
char split = ',';
char s1[32];
char s2[32];
char s3[32];
int8	string_code[MU_LIB_XUHAO_NAME_NUMBER+1];
int32 i,len;
int32	loop_code;
uint32	FT3Pub_number;
uint32	FT3_road_number;
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;
FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3Pub_samp_frame_cfg;
uint32	loop_road;
uint32	loop_uart;
int8	ret_val;
float32	first_rated_value;
int32	temp_int32;
int32	Uart_ID;
int32	Road_ID;
int32	rated_code;


	memset(&all_Src_SV_cfg,0,sizeof(all_Src_SV_cfg));
	memset(&all_cfg_mu_lib_sub_name , 0,sizeof(all_cfg_mu_lib_sub_name));

	sprintf(s1, "MU_FT3Pub_Lib");
//读FT3Sub类型个数
	sprintf(s2, "MU_FT3Pub_Num");								//FT3Pub类型个数
	str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
	if(str!=0){
		p = (char *)ini_splitStr(str, split, 0, &len);
		if(p) {
			FT3Pub_number=ini_str2hex(p);	
			if(FT3Pub_number>MAX_FT3_PORT_NUMBER){
				sprintf(s3,"FT3_Num=%d>16",FT3Pub_number);
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"Not Found1");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
			return	FALSE;
		}
	}
	else{
		sprintf(s3,"Not Found2");
		input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
		return	FALSE;
	}
	
	for(loop_uart =0;loop_uart<FT3Pub_number;loop_uart++){
		sprintf(s2, "MU_FT3Pub%d_Inf",loop_uart + 1);
		str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
		if(str!=0){
//读串口序号
			p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				Uart_ID=ini_str2hex(p);	
				if((Uart_ID<1)||(Uart_ID>MAX_FT3_PORT_NUMBER)){
					sprintf(s3,"Uart=%d<1or>16",Uart_ID);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
					return	FALSE;
				}
			}
			else{
				sprintf(s3,"Uart_ID Not Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
			Uart_ID =Uart_ID -1;
			p_FT3Pub_samp_frame_cfg=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[Uart_ID];
			if(p_FT3Pub_samp_frame_cfg->cfgFlag==SWITCH_ON){
				sprintf(s3,"Port_ID=%d def",Uart_ID+1);
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
			p_FT3Pub_samp_frame_cfg->FT3_Type=SV_FT3_PUB_FLAG;
//FT3Pub报文类型
			p = (char *)ini_splitStr(str, split, 1, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				if(check_FT3Pub_Type_lib(temp_int32)==FALSE){
					sprintf(s3,"lib_ID=%d,err",temp_int32);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}
				p_FT3Pub_samp_frame_cfg->FT3_Sub_Type_Lib_ID=temp_int32;
			}
			else{
				sprintf(s3,"Type No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
				return	FALSE;
			}
//延时时间(1us)0xFFFF从报文获取
			p = (char *)ini_splitStr(str, split, 2, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				p_FT3Pub_samp_frame_cfg->FT3_Sub_delay_us=temp_int32;
			}
			else{
				sprintf(s3,"Delay No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
				return	FALSE;
			}
//抽点
			p = (char *)ini_splitStr(str, split, 3, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				p_FT3Pub_samp_frame_cfg->FT3_Sub_Extract_point_number=temp_int32;
			}
			else{
				sprintf(s3,"Ext No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
				return	FALSE;
			}
//电平取反(1-取反)
			p = (char *)ini_splitStr(str, split, 4, &len);
			if(p) {
				temp_int32=ini_str2hex(p);	
				p_FT3Pub_samp_frame_cfg->FT3_Sub_Level_Reserve_flag=temp_int32;
			}
			else{
				sprintf(s3,"Rev No Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
				return	FALSE;
			}
		}
		else{
			sprintf(s3,"Not Found2");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
			return	FALSE;
		}
//读通道个数
		sprintf(s2, "MU_FT3Pub%d_Road_Num",loop_uart + 1);
		str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
		if(str!=0){
			p = (char *)ini_splitStr(str, split, 0, &len);
			if(p) {
				FT3_road_number=ini_str2hex(p);	
				if(FT3_road_number>MAX_FT3_PUB_ROAD_NUMBER){
					sprintf(s3,"Road=%d>8",FT3_road_number);
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
					return	FALSE;
				}
			}
			else{
				sprintf(s3,"Road Num Not Found");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
				return	FALSE;
			}
		}
		for(loop_road=0;loop_road<FT3_road_number;loop_road++){
//每个通道信息
			sprintf(s2, "MU_FT3Pub%d_%d",loop_uart + 1,loop_road + 1);
			str =(char *) ini_GetVarStr((char *)&s1[0],(char *)&s2[0], &i);
			if(str!=0){
//获得库号,及测点名称
				p = (char *)ini_splitStr(str, split, 3, &len);
				if(p) {
					if(len>=MU_LIB_XUHAO_NAME_NUMBER){
						sprintf(s3,"code len=%d>15",len);
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
						return	FALSE;
					}
					for(loop_code=0;loop_code<len;loop_code++){
						string_code[loop_code]=p[loop_code];
					}
					string_code[loop_code]=0;	
					ret_val = cmp_mu_sub_lib_string(&string_code[0],&p_each_name_lib_cfg);									//获得SV的库号
					if( ret_val== FALSE){							//字符串没有找到
						sprintf(s3,"lib No Found1");
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);
						return	FALSE;
					}
					if(p_each_name_lib_cfg->cfg_flag==SWITCH_ON){
						sprintf(s3,"occupied");
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],4,0,0);					
						return FALSE;
					}
				}
				else{
					sprintf(s3,"lib No Found2");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],5,0,0);
					return	FALSE;
				}
//通道序号
				p = (char *)ini_splitStr(str, split, 0, &len);
				if(p) {
					Road_ID=ini_str2hex(p);	
					if((Road_ID<1)||(Road_ID>MAX_FT3_PUB_ROAD_NUMBER)){
						sprintf(s3,"Road_ID=%d<1or>8",Road_ID);
						input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
						return	FALSE;
					}
				}
				else{
					sprintf(s3,"Road_ID No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],1,0,0);
					return	FALSE;
				}
				Road_ID = Road_ID -1;
//额定码值
				p = (char *)ini_splitStr(str, split, 1, &len);
				if(p) {
					rated_code=ini_str2hex(p);						
				}
				else{
					sprintf(s3,"rated_code No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],2,0,0);
					return	FALSE;
				}
				
//额定码值对应于一次值
				p = (char *)ini_splitStr(str, split, 2, &len);
				if(p) {
					first_rated_value=ini_str2hex(p);	
					first_rated_value = first_rated_value /1000.0f;			//转换为V、A
				}
				else{
					sprintf(s3,"rated value No Found");
					input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
					return	FALSE;
				}

				p_each_name_lib_cfg->cfg_flag=SWITCH_ON;
				p_each_name_lib_cfg->first_rated_value=first_rated_value;						//额定码值对应的一次值
				p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type=FT3_PUB_SAMP_A_TYPE;				//插件类型
				p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID = Uart_ID;							//串口序号从0开始
				p_each_name_lib_cfg->ccd_sAddr.C_Road_ID = Road_ID;							//报文通道序号
				p_each_name_lib_cfg->ccd_sAddr.D_member_ID= VAL_D_MEMBER;							//数值
				p_each_name_lib_cfg->ccd_sAddr.E_GoDataType = TP_INT32_TYPE_E_DATA_TYPE;			//数据类型
				p_each_name_lib_cfg->ccd_sAddr.F_Yaban_ID =0;										//压板
				p_each_name_lib_cfg->ccd_sAddr.G_Bak =0;					  				
			}
			else{				
				sprintf(s3,"lib No Found2");
				input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],3,0,0);
				return	FALSE;
			}
		}
	}

	return TRUE;
}
#endif

#ifdef	AD_SAMP_FUNC_RUN
//从测点名称库的短地址、一次值填入到AD采样的原始来源库的短地址、一次值
int8 input_src_AD_SvFrameCfg_from_name_lib(void)
{
char s1[32];
char s2[32];
char s3[32];
EACH_AD_SAMP_CONFIG_STRUCT		*p_each_samp_config;
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;
uint32	loop_road;

//将名称库的一次值填入到cfg的结构体中
//先找交流的通道
	for(loop_road=0;loop_road<MAX_MU_AC_LIB_NAME_NUMBER;loop_road++)
	{
		p_each_name_lib_cfg = &all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[loop_road];
		if(p_each_name_lib_cfg->cfg_flag !=SWITCH_ON){				//没有配置
			continue;
		}
		if(p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type!=AD_SAMP_A_TYPE){
			continue;
		}
		p_each_samp_config=&all_Src_SV_cfg.AD_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].AD_samp_peizhi[p_each_name_lib_cfg->ccd_sAddr.C_Road_ID];
		if(p_each_samp_config->samp_config_flag==SWITCH_ON){
			sprintf(s1,"in AD AC sampcfg");
			sprintf(s2,"road=%d",loop_road+1);
			sprintf(s3,"occupied");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}

		
		if(loop_road<AC_U_TYPE_NUMBER){					//为交流电压
//交流电压为线电压
			if(loop_road<AC_ABC_U_TYPE_NUMBER)			//ABC相成组电压
			{
				p_each_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value/1.73205f;			//转换为相电压，单位为V
				p_each_samp_config->road_property = AC_VOLTAGE_TYPE;
				p_each_samp_config->lsb_val = 10.0f; // @wenjunf:输出码值变为：10mV->10uf
			}
			else										//电压单独量
			{
				p_each_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;			//单位为V
				p_each_samp_config->road_property = AC_VOLTAGE_TYPE;
				p_each_samp_config->lsb_val = 10.0f; // @wenjunf:输出码值变为：10mV->10uf
			}
		}
		else{								//为交流电流
			p_each_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;
			p_each_samp_config->road_property = AC_CURRENT_TYPE;
			p_each_samp_config->lsb_val = 1.0f; // @wenjunf:输出码值变为：1mA->1uA
		}
		p_each_samp_config->samp_config_flag=SWITCH_ON;
		p_each_samp_config->road_name_code= loop_road + 1;
		all_Src_SV_cfg.AD_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].cfgFlag =SWITCH_ON;

	}

//再找直流的通道
	for(loop_road=0;loop_road<MAX_MU_DC_LIB_NAME_NUMBER;loop_road++)
	{
		p_each_name_lib_cfg = &all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[loop_road];
		if(p_each_name_lib_cfg->cfg_flag !=SWITCH_ON){				//没有配置
			continue;
		}
		if(p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type!=AD_SAMP_A_TYPE){
			continue;
		}
		p_each_samp_config=&all_Src_SV_cfg.AD_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].AD_samp_peizhi[p_each_name_lib_cfg->ccd_sAddr.C_Road_ID];
		if(p_each_samp_config->samp_config_flag==SWITCH_ON){
			sprintf(s1,"in AD DC sampcfg");
			sprintf(s2,"road=%d",loop_road+1);
			sprintf(s3,"occupied");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}

		p_each_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;			//额定码值对应的一次值
		if(loop_road<DC_U_TYPE_NUMBER){					//为直流电压
			p_each_samp_config->road_property = DC_0_5V_VOLTAGE_TYPE;			
			p_each_samp_config->lsb_val = 10.0f; // @wenjunf:输出码值变为：10mV->10uf
		}
		else{											//为直流电流
			p_each_samp_config->road_property = DC_0_5V_CURRENT_TYPE;						
			p_each_samp_config->lsb_val = 1.0f; // @wenjunf:输出码值变为：1mA->1uA
		}
		p_each_samp_config->samp_config_flag=SWITCH_ON;
		p_each_samp_config->road_name_code= loop_road +1 ;
		all_Src_SV_cfg.AD_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].cfgFlag =SWITCH_ON;
	}

	return	TRUE;
}
#endif

#ifdef	FT3_SUB_FUNC_RUN
//从测点名称库的短地址、一次值填入到FT3Sub订阅的原始来源库的短地址、一次值
int8 input_src_FT3_Sub_SvFrameCfg_from_name_lib(void)
{
char s1[32];
char s2[32];
char s3[32];
FT3SUB_SAMP_FRAME_CFG_STRUCT	*p_FT3_Sub_Pub_SvFrameCfg;
EACH_FT3_SAMP_FRAME_CFG_STRUCT	*p_each_FT3_samp_config;		
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;
uint32	loop_road;

//将名称库的一次值填入到cfg的结构体中
//先找交流的通道
	for(loop_road=0;loop_road<MAX_MU_AC_LIB_NAME_NUMBER;loop_road++)
	{
		p_each_name_lib_cfg = &all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[loop_road];
		if(p_each_name_lib_cfg->cfg_flag !=SWITCH_ON){				//没有配置
			continue;
		}
		if(p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type!=FT3_SUB_SAMP_A_TYPE){
			continue;
		}
		p_each_FT3_samp_config=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].FT3_Sub_samp_peizhi[p_each_name_lib_cfg->ccd_sAddr.C_Road_ID];
		if(p_each_FT3_samp_config->samp_config_flag==SWITCH_ON){
			sprintf(s1,"in FT3Sub AC sampcfg");
			sprintf(s2,"road=%d",loop_road+1);
			sprintf(s3,"occupied");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}

		
		p_each_FT3_samp_config->rated_code=p_each_name_lib_cfg->rated_code;
		p_each_FT3_samp_config->zero_code=p_each_name_lib_cfg->zero_code;

		if(loop_road<AC_U_TYPE_NUMBER){					//为交流电压
			if(loop_road<AC_ABC_U_TYPE_NUMBER)			//ABC相成组电压
			{
				p_each_FT3_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value/1.73205f;		//转换为相电压，单位为V
				p_each_FT3_samp_config->road_property = AC_VOLTAGE_TYPE;
				p_each_FT3_samp_config->lsb_val = 10.0f;
			}
			else										//电压单独量
			{
				p_each_FT3_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;		//转换为相电压，单位为V
				p_each_FT3_samp_config->road_property = AC_VOLTAGE_TYPE;
				p_each_FT3_samp_config->lsb_val = 10.0f;
			}
		}
		else{								//为交流电流
			p_each_FT3_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;
			p_each_FT3_samp_config->road_property = AC_CURRENT_TYPE;
			p_each_FT3_samp_config->lsb_val = 1.0f;
		}
		p_each_FT3_samp_config->kedu_coeff=(p_each_FT3_samp_config->first_rated_value*1000.0f)/(p_each_FT3_samp_config->rated_code * p_each_FT3_samp_config->lsb_val);
		
//计算给FPGA的参数
		p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID];
		p_each_FT3_samp_config->fpga_coeff =(uint32)(p_each_FT3_samp_config->kedu_coeff * FPGA_SV_COEFF_ENLARGE_TIME);
		p_each_FT3_samp_config->fpga_zero=p_each_FT3_samp_config->zero_code;
		p_each_FT3_samp_config->fpga_delay_clk=p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_delay_FPGA_clk;


		p_each_FT3_samp_config->samp_config_flag=SWITCH_ON;
		p_each_FT3_samp_config->road_name_code= loop_road + 1;
		all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].cfgFlag =SWITCH_ON;

	}

//再找直流的通道
	for(loop_road=0;loop_road<MAX_MU_DC_LIB_NAME_NUMBER;loop_road++)
	{
		p_each_name_lib_cfg = &all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[loop_road];
		if(p_each_name_lib_cfg->cfg_flag !=SWITCH_ON){				//没有配置
			continue;
		}
		if(p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type!=FT3_SUB_SAMP_A_TYPE){
			continue;
		}
		p_each_FT3_samp_config=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].FT3_Sub_samp_peizhi[p_each_name_lib_cfg->ccd_sAddr.C_Road_ID];
		if(p_each_FT3_samp_config->samp_config_flag==SWITCH_ON){
			sprintf(s1,"in FT3Sub DC sampcfg");
			sprintf(s2,"road=%d",loop_road+1);
			sprintf(s3,"occupied");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}

		p_each_FT3_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;			//额定码值对应的一次值
		p_each_FT3_samp_config->rated_code=p_each_name_lib_cfg->rated_code;

		if(loop_road<DC_U_TYPE_NUMBER){					//为直流电压			
			p_each_FT3_samp_config->lsb_val = 10.0f;
		}
		else{											//为直流电流						
			p_each_FT3_samp_config->lsb_val = 1.0f;
		}

		p_each_FT3_samp_config->kedu_coeff=(p_each_FT3_samp_config->first_rated_value*1000.0f)/(p_each_FT3_samp_config->rated_code * p_each_FT3_samp_config->lsb_val);
		
//计算给FPGA的参数
		p_FT3_Sub_Pub_SvFrameCfg =&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID];
		p_each_FT3_samp_config->fpga_coeff =(uint32)(p_each_FT3_samp_config->kedu_coeff * FPGA_SV_COEFF_ENLARGE_TIME);
		p_each_FT3_samp_config->fpga_zero=p_each_FT3_samp_config->zero_code;
		p_each_FT3_samp_config->fpga_delay_clk=p_FT3_Sub_Pub_SvFrameCfg->FT3_Sub_delay_FPGA_clk;		
		
		p_each_FT3_samp_config->samp_config_flag=SWITCH_ON;
		p_each_FT3_samp_config->road_name_code= loop_road +1 ;
		all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].cfgFlag =SWITCH_ON;
	}

	return	TRUE;
}
#endif

#ifdef	FT3_PUB_FUNC_RUN
//从测点名称库的短地址、一次值填入到FT3Pub发布原始来源库的短地址、一次值
int8 input_src_FT3_Pub_SvFrameCfg_from_name_lib(void)
{
char s1[32];
char s2[32];
char s3[32];
EACH_FT3_SAMP_FRAME_CFG_STRUCT	*p_each_FT3_samp_config;		
EACH_NAME_LIB_CFG_STRUCT	*p_each_name_lib_cfg;
uint32	loop_road;

//将名称库的一次值填入到cfg的结构体中
//先找交流的通道
	for(loop_road=0;loop_road<MAX_MU_AC_LIB_NAME_NUMBER;loop_road++)
	{
		p_each_name_lib_cfg = &all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[loop_road];
		if(p_each_name_lib_cfg->cfg_flag !=SWITCH_ON){				//没有配置
			continue;
		}
		if(p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type!=FT3_PUB_SAMP_A_TYPE){
			continue;
		}
		p_each_FT3_samp_config=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].FT3_Sub_samp_peizhi[p_each_name_lib_cfg->ccd_sAddr.C_Road_ID];
		if(p_each_FT3_samp_config->samp_config_flag==SWITCH_ON){
			sprintf(s1,"in FT3Pub AC sampcfg");
			sprintf(s2,"road=%d",loop_road+1);
			sprintf(s3,"occupied");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}

		p_each_FT3_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;
		if(loop_road<AC_U_TYPE_NUMBER){					//为交流电压
			p_each_FT3_samp_config->road_property = AC_VOLTAGE_TYPE;
			p_each_FT3_samp_config->lsb_val = 10.0f;
		}
		else{								//为交流电流
			p_each_FT3_samp_config->road_property = AC_CURRENT_TYPE;
			p_each_FT3_samp_config->lsb_val = 1.0f;
		}
		p_each_FT3_samp_config->samp_config_flag=SWITCH_ON;
		p_each_FT3_samp_config->road_name_code= loop_road + 1;
		all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].cfgFlag =SWITCH_ON;

	}

//再找直流的通道
	for(loop_road=0;loop_road<MAX_MU_DC_LIB_NAME_NUMBER;loop_road++)
	{
		p_each_name_lib_cfg = &all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[loop_road];
		if(p_each_name_lib_cfg->cfg_flag !=SWITCH_ON){				//没有配置
			continue;
		}
		if(p_each_name_lib_cfg->ccd_sAddr.A_Func_Slot_Type!=FT3_PUB_SAMP_A_TYPE){
			continue;
		}
		p_each_FT3_samp_config=&all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].FT3_Sub_samp_peizhi[p_each_name_lib_cfg->ccd_sAddr.C_Road_ID];
		if(p_each_FT3_samp_config->samp_config_flag==SWITCH_ON){
			sprintf(s1,"in FT3Pub DC sampcfg");
			sprintf(s2,"road=%d",loop_road+1);
			sprintf(s3,"occupied");
			input_cfg_ini_err_ccd_sub(FILE_CFG_ERROR_FLAG,(int8*)&s1[0],(int8*)&s2[0],(int8 *)&s3[0],0,0,0);
			return	FALSE;
		}

		p_each_FT3_samp_config->first_rated_value=p_each_name_lib_cfg->first_rated_value;			//额定码值对应的一次值
		if(loop_road<DC_U_TYPE_NUMBER){					//为直流电压			
			p_each_FT3_samp_config->lsb_val = 10.0f;
		}
		else{											//为直流电流						
			p_each_FT3_samp_config->lsb_val = 1.0f;
		}
		p_each_FT3_samp_config->samp_config_flag=SWITCH_ON;
		p_each_FT3_samp_config->road_name_code= loop_road +1 ;
		all_Src_SV_cfg.FT3_Sub_SvFrameCfg[p_each_name_lib_cfg->ccd_sAddr.B_Slot_ID].cfgFlag =SWITCH_ON;
	}

	return	TRUE;
}
#endif

//根据字符串获得库号
//输入p_lib_name_int8--字符串
//输出库号序，p_each_name_lib_cfg--返回库指针
//返回 TRUE--找到库名称，FALSE--没有找到
int8 cmp_mu_sub_lib_string(int8 *p_lib_name_int8, EACH_NAME_LIB_CFG_STRUCT	**p_each_name_lib_cfg)
{
int8	ret_val;
uint16	loop_road;

	ret_val = FALSE;

//先比较交流量
	for(loop_road=0;loop_road<MAX_MU_AC_LIB_NAME_NUMBER;loop_road++){
		if(strcmp((char *)p_lib_name_int8,(const char *)&MU_AC_LIB_XUHAO_NAME_DEF[loop_road][0])==0){		//字符串相等
			ret_val=TRUE;
			*p_each_name_lib_cfg =&all_cfg_mu_lib_sub_name.AC_sub_name_cfg_lib_inf[loop_road];
			break;
		}
	}

	if(ret_val==FALSE){				//比较直流
		for(loop_road=0;loop_road<MAX_MU_DC_LIB_NAME_NUMBER;loop_road++){
			if(strcmp((char *)p_lib_name_int8,(const char *)&MU_DC_LIB_XUHAO_NAME_DEF[loop_road][0])==0){		//字符串相等
				ret_val=TRUE;
				*p_each_name_lib_cfg =&all_cfg_mu_lib_sub_name.DC_sub_name_cfg_lib_inf[loop_road];
				break;
			}
		}
	}

	return ret_val;
}

#endif
