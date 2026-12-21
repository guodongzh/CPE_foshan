#ifndef _REPORT_MANAGE_PROG_H__
#define _REPORT_MANAGE_PROG_H__

//操作报告序号
#define		OPERATE_TYPE_ERR					1			//类型不正确
#define		OPERATE_DOWNLOAD_CCD_FILE			2			//下载CCD文件
#define		OPERATE_DOWNLOAD_CFG_FILE			3			//下载CFG文件
#define		OPERATE_FIRE_SETTING				8			//固化定值文件

#define		OPERATE_FIRE_AC_KEDU_COEFF			10			//固化交流刻度系数
#define		OPERATE_FIRE_AC_ANGLE				11			//固化交流角度
#define		OPERATE_FIRE_AC_ZERO				12			//固化交流零漂
#define		OPERATE_FIRE_DC_KEDU_LOW_COEFF			13			//固化直流刻度低系数
#define		OPERATE_FIRE_DC_KEDU_HI_COEFF			14			//固化直流刻度高系数


#define		OPERATE_TOOLS_MANUAL_DO_OUT				20			//工具传动开出
#define		OPERATE_SINGLE_RESET					21			//信号复归


// SOE报文类型
typedef enum
{
    MCTRL_CAN_DO_SOE_REPORT_TYPE = 0,  // 1 主控发送给DO的Can出口命令
    MCTRL_CAN_DI_QD_SOE_REPORT_TYPE,   // 2 主控发送给DI的Can启动命令
    DI_CAN_SOE_REORT_TYPE,             // 3 Can网接收DI的SOE报文
    DI_QD_LOGIC_RET_SOE_REPORT_TYPE,   // 4 DI插件启动逻辑返校
    DI_QD_RELAY_RET_SOE_REPORT_TYPE,   // 5 DI插件启动接点返校
    DO_CAN_LOGIC_RET_SOE_REPORT_TYPE,  // 6 DO插件开出逻辑返校
    DO_CAN_RELAY_RET_SOE_REPORT_TYPE,  // 7 DO插件开出接点返校
    GOSUB_QD_OP_SOE_REPORT_TYPE,       // 8 GooseSub启动操作允许
    GOSUB_SOE_REPORT_TYPE,             // 9 GooseSub
    GOPUB_SOE_REPORT_TYPE,             // 10 GoosePub
	OP_CAN_SOE_REORT_TYPE,             // 11 Can网接收OP的SOE报文
    MAX_SOE_REPORT_TYPE
} SOE_REPORT_TYPE_ENUM;

#define	REPORT_NO_DIS_PARAM_TYPE	 0x00	//不显示参数
#define REPORT_DIS_TYPE_SIGNED_DEC   0x01  // 有符号十进制数显示
#define REPORT_DIS_TYPE_UNSIGNED_DEC 0x02  // 无符号十进制数显示
#define REPORT_DIS_TYPE_HEX          0x11  // 十六进制数显示
#define REPORT_DIS_TYPE_FLOAT        0x21  // 浮点数显示

#define MAX_RESULT_LENGTH            30  // 结果信息最大长度
#define MAX_OPERATE_LENGTH           30  // 结果信息最大长度


// 输入告警报文输入信息
typedef struct
{
    uint8    Alm_ID;         // 告警序号，从0开始
    uint8    dis_type;       // 显示类型
    uint32   Alm_new_state;  // 新告警状态
    uint32   Alm_old_state;  // 旧告警状态
    uint32   utc_time;       // UTC时间
	uint32	 uSec_100;			//100us
} INPUT_ALM_PACK_REPORT_INF_STRUCT;

// 输入操作报文输入信息
typedef struct
{
    uint8    Operate_ID;     // 操作序号，从0开始
    uint8    dis_type;       // 显示类型
	uint8	 Operate_result;	//操作结果 1-成功，0--失败
    uint32   Operate_new_state;  // 新操作状态  1-- 正确，0-出错
    uint32   Operate_old_state;  // 旧告警状态
    uint32   utc_time;       // UTC时间
    uint32   uSec_100;          //100us
} INPUT_OPERATE_PACK_REPORT_INF_STRUCT;

// 填写告警报告信息
typedef struct
{
    uint8 Alm_ID;         // 告警序号
    uint8 Alm_new_state;  // 新的值
} INPUT_ALM_REPORT_INF_STRUCT;

// 填写操作报告信息
typedef struct
{
    uint32	Operate_ID;         // 操作序号
	uint32	Operate_result;	//操作结果 1-成功，0--失败
	uint32	state_dis_mode;			//值的显示方式
    uint32	Operate_old_state;  // 旧的值
    uint32	Operate_new_state;  // 新的值
} INPUT_OPERATE_REPORT_INF_STRUCT;

// 输入结果报文输入信息
typedef struct
{
    uint8    result;        // 结果，0失败  1成功
    uint32   utc_time;      // UTC时间
	uint32	 uSec_100;
} INPUT_RES_PACK_REPORT_INF_STRUCT;

// #############################################################
#define MAX_LOOP_REPORT_SAVE_QUEUE_NUMBER 16  // 循环存盘报文队列深度
#define MAX_SAVE_REPORT_LENGTH            128

// ###################################################################
// DO插件的相关SOE报文
typedef struct
{
	uint32		utc_time;		 //SOC时间
	uint32		uSec_100;		//100us时间戳
	uint32		slot_ID;          // 插件序号
    uint32		Dest_Can_Addr;    // Can地址
    uint32		Group_SOE_ID;     // 组序号或测点序号
    uint32		operate_flag;     // 向DO插件发送CAN操作动作报文标志，SWITCH_ON-动作报文，SWITCH_OFF-收回报文
    uint32		value_old;        // 旧值
    uint32		value_new;        // 新值
	uint32		dis_type;		  //显示数据类型
}EACH_DIO_SLOT_SOE_INF_STRUCT;


typedef struct
{
	uint32		Soe_Report_type;  // SOE报文类型
	union{
		EACH_DIO_SLOT_SOE_INF_STRUCT	DIO_soe_save_inf;				//DIO的SOE信息
		StruGsCmdRply					Goose_cmd_Rply;					//GooseSub的SOE信息
	}soe_inf;

}EACH_SOE_INF_STRUCT;

#define		MAX_INT_SOE_INF_QUEUE_NUMBER		0x7F

typedef struct
{
    uint8								 soe_wr_p;			// 写指针
    uint8								 soe_rd_p;			// 读指针
    EACH_SOE_INF_STRUCT					 each_soe_inf[MAX_INT_SOE_INF_QUEUE_NUMBER+1];
} ALL_TYPE_INT_SOE_REPORT_QUEUE_STRUCT;

// 每个控制帧队列
typedef struct
{
    uint8 report_buff[MAX_SAVE_REPORT_LENGTH];  // SOE报文的数据
} EACH_REPORT_BUFF_STRUCT;


// 循环报告存盘队列
typedef struct
{
    uint8                   socket_wr_p;  // 写指针
    uint8                   socket_rd_p;  // 读指针
    EACH_REPORT_BUFF_STRUCT each_Report[MAX_LOOP_REPORT_SAVE_QUEUE_NUMBER];
} LOOP_REPORT_SAVE_QUEUE_STRUCT;

// #########################################################################################

int8 Pack_Soe_Report(uint8                            *p_report_buff,
                     int8                             *p_Soe_Core_Name,
                     EACH_SOE_INF_STRUCT			  *p_soe_inf,
                     int8                             *p_Soe_content,
                     int8                             *p_soe_param);
int8 Pack_Alm_Report(uint8 *p_report_buff, int8 *p_Core_name, INPUT_ALM_PACK_REPORT_INF_STRUCT *p_Alm_inf, int8 *p_alm_param);
int8 Pack_Operate_Report(uint8 *p_report_buff, int8 *p_Core_name, INPUT_OPERATE_PACK_REPORT_INF_STRUCT *p_Operate_inf,int8 *p_content, int8 *p_alm_param);
int8 Pack_Result_Report(uint8                            *p_report_buff,
                        uint8                             result,
                        int8                             *p_Core_name,
                        INPUT_RES_PACK_REPORT_INF_STRUCT *p_Res_inf,
                        int8                             *p_content,
                        int8                             *p_res_param);
void send_Equ_report(uint32 report_type, uint8 *p_uint8);
void init_report_manage(void);
int8 MCtrl_Can_DIO_Soe_Report_Save_Flash(EACH_SOE_INF_STRUCT *p_int_Soe_inf, uint8 *p_report_dest);
int8 GooseSub_Cmd_Soe_Report_Save_Flash(EACH_SOE_INF_STRUCT *p_int_Soe_inf, uint8 *p_report_dest);
void Input_Alm_Report_Save_Flash(INPUT_ALM_REPORT_INF_STRUCT *p_Alm_Report_inf, int8 *p_param);
void Input_Operate_Report_Save_Flash(INPUT_OPERATE_REPORT_INF_STRUCT *p_Operate_Report_inf,int8 *p_content, int8 *p_param);
void Send_Result_Report_Without_Save_Flash(uint8 result, int8 *p_content, int8 *p_param);

int8 Pop_Int_soe_inf_queue(uint8 *p_Soe_socket_dest);
void Push_Loop_Report_Save_Flash_queue(uint8 *p_Soe_socket_src);
int8 Pop_Loop_Report_Save_Flash_queue(uint8 *p_report_dest);

void input_GooseSub_cmd_SOE_inf_prog(StruGsCmdRply *tGsCmd);
void judge_DI_Slot_SOE_prog(uint32 sel_soc, uint32 sel_us_100, uint8 SrcCanID, uint8 *p_report_buff);
void judge_OP_Slot_SOE_prog(uint32_t sel_soc, uint32_t sel_us_100, uint8_t SrcCanID, uint8_t *p_report_buff);
void input_DI_qd_Slot_SOE_prog(uint32 Soe_Type,
                               uint32 sel_soc,
                               uint32 sel_100us,
                               uint8  SrcCanID,
                               uint8  qd_state_new,
                               uint8  qd_state_old,
                               uint8  operate_flag);
void judge_DO_Slot_SOE_prog(uint32 soe_type, uint32 sel_soc, uint32 sel_us_100, uint8 SrcCanID, uint8 *p_report_buff);
void Mctrl_Send_Do_soe(uint8 GrpNo, uint8 NoInGrp_new, uint8 NoInGrp_old, uint8 DestCanID, uint8 operate_flag);

#endif
