#include "../app_common_prog/must_all_include.h"

uint16 pii_read16_qd(const void *p)
{
    uint16       result;
    const uint8 *pdata;

    pdata  = (const uint8 *)p;
    result = *pdata++ << 8;
    result += *pdata;

    return (result);
}

uint32 pii_read32_qd(const void *p)
{
    uint32       result;
    const uint8 *pdata;

    pdata  = (const uint8 *)p;
    result = *pdata++ << 24;
    result += *pdata++ << 16;
    result += *pdata++ << 8;
    result += *pdata;

    return (result);
}

// 判断最高位是否为 1
// 如为1 返回 FALSE  其它返回 TRUE
int8 asn1_judge_high_bit_qd(const tAsn1Datan *p)
{
    int8 ret_val;

    ret_val = TRUE;

    if ((p->value.data[0] & 0x80) != 0)
    {
        ret_val = FALSE;
    }
    return ret_val;
}

// 从ASN.1读取整数
void asn1_readInt_qd(uint32 *i, tAsn1Data *p)
{
    uint16 len;

    if (0 == p->dlen)
    {
        *i = p->LOrS;
    }
    else
    {
        len = p->len * 256 + p->LOrS;

        if (1 == len)
        {
            *i = (p->value.data[0] >> 24) & 0xff;
        }
        else if (2 == len)
        {
            *i = (p->value.data[0] >> 16) & 0xffff;
        }
        else if (3 == len)
        {
            *i = (p->value.data[0] >> 8) & 0xffffff;
        }
        else if (4 == len)
        {
            *i = p->value.data[0];
        }
        else if (5 == len)
        {
            *i = ((p->value.data[1] >> 24) & 0xff) + p->value.data[0] * 0x100;
        }
        else
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Location = PROG_ERR_PII_ASN1_1;
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Number++;
            *i = p->value.data[0];
        }
    }
}

// 从ASN.1读取整数
void asn1_readIntn_qd(uint32 *i, const tAsn1Datan *p)
{
    uint16 len;
    uint32 u32temp = 0;

    len = p->len;

    if (1 == len)
    {
        u32temp = p->value.data[0];
    }
    else if (2 == len)
    {
        u32temp = p->value.data[0];
        u32temp = ((u32temp << 8) & 0x0000ff00) + p->value.data[1];
    }
    else if (3 == len)
    {
        u32temp = p->value.data[0];
        u32temp = ((u32temp << 8) & 0x0000ff00) + p->value.data[1];
        u32temp = ((u32temp << 8) & 0x00ffff00) + p->value.data[2];
    }
    else if (4 == len)
    {
        u32temp = p->value.data[0];
        u32temp = ((u32temp << 8) & 0x0000ff00) + p->value.data[1];
        u32temp = ((u32temp << 8) & 0x00ffff00) + p->value.data[2];
        u32temp = ((u32temp << 8) & 0xffffff00) + p->value.data[3];
    }
    else if (5 == len)
    {
        u32temp = p->value.data[1];
        u32temp = ((u32temp << 8) & 0x0000ff00) + p->value.data[2];
        u32temp = ((u32temp << 8) & 0x00ffff00) + p->value.data[3];
        u32temp = ((u32temp << 8) & 0xffffff00) + p->value.data[4];
    }
    else
    {
        u32temp                                                         = p->value.data[0];
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Location = PROG_ERR_PII_ASN1_2;
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Number++;
    }

    *i = u32temp;
}

uint32 asn1_readInt32_qd(tAsn1Data *p)
{
    STRUCT_32_TO_8 *value_32_to_8_pt;
    uint32          i;

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Location = 64;
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Number++;
        return FALSE;
    }
    value_32_to_8_pt = (STRUCT_32_TO_8 *)&p->value.data[0];

    i = 0;
    i = value_32_to_8_pt->value_l2 & 0x000000ff;
    i += (value_32_to_8_pt->value_l1 << 8) & 0x0000ff00;
    i += (value_32_to_8_pt->value_h2 << 16) & 0x00ff0000;
    i += (value_32_to_8_pt->value_h1 << 24) & 0xff000000;
    return i;
}

// 根据Ed2.0 默认int长度为5字节
uint32 asn1_readInt32n_qd(tAsn1Datan *p)
{
    uint32 i;
    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Location = 65;
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.Prog_Err_Number++;
        return FALSE;
    }
    i = 0;
    i = p->value.data[1];
    i = (i << 8) & 0xffffff00;
    i += p->value.data[2];
    i = (i << 8) & 0xffffff00;
    i += p->value.data[3];
    i = (i << 8) & 0xffffff00;
    i += p->value.data[4];
    return i;
}