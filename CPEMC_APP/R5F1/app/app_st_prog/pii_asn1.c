#include "../app_common_prog/must_all_include.h"

uint16 pii_read16(const void *p)
{
    uint16       result;
    const uint8 *pdata;

    pdata  = (const uint8 *)p;
    result = *pdata++ << 8;
    result += *pdata;

    return (result);
}

uint32 pii_read32(const void *p)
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
int8 asn1_judge_high_bit(const tAsn1Datan *p)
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
void asn1_readInt(uint32 *i, const tAsn1Data *p)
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
void asn1_readIntn(uint32 *i, const tAsn1Datan *p)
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

/*
// 将int写入ASN.1，len不随数据大小变化
void asn1_writeInt(uint32 i, tAsn1Data * p)
{
        STRUCT_32_TO_8* value_32_to_8_pt;

        value_32_to_8_pt = (STRUCT_32_TO_8*)&p->value.data[0];

        if(0x80 > i)
        {
                value_32_to_8_pt->value_h1 = (uint32)i;
                value_32_to_8_pt->value_h2 = 0;
                value_32_to_8_pt->value_l1 = 0;
                value_32_to_8_pt->value_l2 = 0;
        }
        else if(0x8000 > i)
        {

                value_32_to_8_pt->value_h1 = (uint32)(i >> 8);
                value_32_to_8_pt->value_h2 = (uint32)i;
                value_32_to_8_pt->value_l1 = 0;
                value_32_to_8_pt->value_l2 = 0;
        }
        else if(0x800000 > i)
        {

                value_32_to_8_pt->value_h1 = (uint32)(i >> 16);
                value_32_to_8_pt->value_h2 = (uint32)(i >> 8);
                value_32_to_8_pt->value_l1 = (uint32)i;
                value_32_to_8_pt->value_l2 = 0;
        }
        else
        {

                value_32_to_8_pt->value_h1 = (uint32)(i >> 24);
                value_32_to_8_pt->value_h2 = (uint32)(i >> 16);
                value_32_to_8_pt->value_l1 = (uint32)(i >> 8);
                value_32_to_8_pt->value_l2 = (uint32)i;
        }
}
*/

// 将int写入ASN.1，len不随数据大小变化 *///修改实时库数值使用
// check_tag_flag --写TAG标志
int8 asn1_writeIntn(uint32 i, tAsn1Datan *p, int8 check_tag_flag)
{

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 13;
        return FALSE;
    }
    if (check_tag_flag == TRUE)
    {
        if ((p->tag != 0x85) && (p->tag != 0x84))
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_err_tag          = p->tag;  // 出错的tag
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 14;
            return FALSE;
        }
    }

    if (p->len == 1)
    {
        p->value.data[0] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 2)
    {
        p->value.data[0] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[1] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 3)
    {
        p->value.data[0] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[1] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[2] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 4)
    {
        p->value.data[0] = (uint8)((i >> 24) & 0x000000ff);
        p->value.data[1] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[2] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[3] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 5)
    {
        p->value.data[0] = 0;
        p->value.data[1] = (uint8)((i >> 24) & 0x000000ff);
        p->value.data[2] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[3] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[4] = (uint8)(i & 0x000000ff);
    }
    else
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 15;
        return FALSE;
    }
    return TRUE;
}

// 将int写入ASN.1，len不随数据大小变化 *///修改实时库数值使用
// check_tag_flag --写TAG标志
// 写入有符号数
int8 asn1_write_signed_Intn(int32 i, tAsn1Datan *p)
{

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 51;
        return FALSE;
    }

    if (p->tag != 0x85)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_err_tag          = p->tag;  // 出错的tag
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 52;
        return FALSE;
    }

    if (p->len <= 1)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 53;
        return FALSE;
    }
    else if (p->len == 2)
    {
        if (i < 0)
        {
            p->value.data[0] = 0xff;
        }
        else
        {
            p->value.data[0] = 0;
        }
        p->value.data[1] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 3)
    {
        if (i < 0)
        {
            p->value.data[0] = 0xff;
        }
        else
        {
            p->value.data[0] = 0;
        }
        p->value.data[1] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[2] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 4)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 54;
        return FALSE;
    }
    else if (p->len == 5)
    {
        if (i < 0)
        {
            p->value.data[0] = 0xff;
        }
        else
        {
            p->value.data[0] = 0;
        }
        p->value.data[1] = (uint8)((i >> 24) & 0x000000ff);
        p->value.data[2] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[3] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[4] = (uint8)(i & 0x000000ff);
    }
    else
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 55;
        return FALSE;
    }
    return TRUE;
}

// 将int写入ASN.1，len不随数据大小变化 *///修改实时库数值使用
// check_tag_flag --写TAG标志
// 无符号数
int8 asn1_write_unsigned_Intn(uint32 i, tAsn1Datan *p)
{

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 61;
        return FALSE;
    }

    if (p->tag != 0x86)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_err_tag          = p->tag;  // 出错的tag
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 62;
        return FALSE;
    }

    if (p->len == 1)
    {
        p->value.data[0] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 2)
    {
        p->value.data[0] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[1] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 3)
    {
        p->value.data[0] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[1] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[2] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 4)
    {
        p->value.data[0] = (uint8)((i >> 24) & 0x000000ff);
        p->value.data[1] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[2] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[3] = (uint8)(i & 0x000000ff);
    }
    else if (p->len == 5)
    {
        p->value.data[0] = 0;
        p->value.data[1] = (uint8)((i >> 24) & 0x000000ff);
        p->value.data[2] = (uint8)((i >> 16) & 0x000000ff);
        p->value.data[3] = (uint8)((i >> 8) & 0x000000ff);
        p->value.data[4] = (uint8)(i & 0x000000ff);
    }
    else
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 63;
        return FALSE;
    }
    return TRUE;
}

uint32 asn1_readInt32(tAsn1Data *p)
{
    STRUCT_32_TO_8 *value_32_to_8_pt;
    uint32          i;

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 64;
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
uint32 asn1_readInt32n(tAsn1Datan *p)
{
    uint32 i;
    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 65;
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

uint8 asn1_readBoolRtn(tAsn1Datan *p)
{
    uint8 u8Val;
    u8Val = p->value.BoolVal;
    return u8Val;
}

// check_tag_flag  --检查TAG标志 TRUE--检查
// 返回 FALSE --出错
// TRUE--正确
int8 asn1_writeBooln(int8 val, tAsn1Datan *p_asn1, int8 check_tag_flag)
{
    if (p_asn1 == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 21;
        return FALSE;
    }
    if (check_tag_flag == TRUE)
    {
        if (p_asn1->tag != GOOSE_TAG_BOOLEAN)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_err_tag          = p_asn1->tag;  // 出错的tag
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 22;
            return FALSE;
        }
        if (p_asn1->len != 1)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 23;
            return FALSE;
        }
    }
    p_asn1->value.BoolVal = val;
    return TRUE;
}

/*
// 将int写入ASN.1，len随数据大小变化
void  asn1_writeVarInt(uint32 i, tAsn1Data * p)
{
        STRUCT_32_TO_8* value_32_to_8_pt;

        value_32_to_8_pt = (STRUCT_32_TO_8*)&p->value.data[0];

        if(0x80 > i)
        {
                p->LOrS= 1;
                value_32_to_8_pt->value_h1 = (uint8)i;
                value_32_to_8_pt->value_h2 = 0;
                value_32_to_8_pt->value_l1 = 0;
                value_32_to_8_pt->value_l2 = 0;
        }
        else if(0x8000 > i)
        {
                p->LOrS = 2;
                value_32_to_8_pt->value_h1 = (uint8)(i >> 8);
                value_32_to_8_pt->value_h2 = (uint8)i;
                value_32_to_8_pt->value_l1 = 0;
                value_32_to_8_pt->value_l2 = 0;
        }
        else if(0x800000 > i)
        {
                p->LOrS = 3;
                value_32_to_8_pt->value_h1 = (uint8)(i >> 16);
                value_32_to_8_pt->value_h2 = (uint8)(i >> 8);
                value_32_to_8_pt->value_l1 = (uint8)i;
                value_32_to_8_pt->value_l2 = 0;
        }
        else
        {
                p->LOrS = 4;
                value_32_to_8_pt->value_h1 = (uint8)(i >> 24);
                value_32_to_8_pt->value_h2 = (uint8)(i >> 16);
                value_32_to_8_pt->value_l1 = (uint8)(i >> 8);
                value_32_to_8_pt->value_l2 = (uint8)i;
        }

        p->len =0;
        p->dlen=1;
}


// 将int写入ASN.1，len随数据大小变化
//初始化使用
void  asn1_writeVarIntn(uint32 i, tAsn1Datan * p )
{

        if (p==NULL)
        {
                return;
        }

        if(0x80 > i)
        {
                p->len= 1;
                p->value.data[0] = (uint8 )(i&0x000000ff);
        }
        else if(0x8000 > i)
        {
                p->len= 2;
                p->value.data[0] = (uint8 )((i>>8)&0x000000ff);
                p->value.data[1] = (uint8 )(i&0x000000ff);
        }
        else if(0x800000 > i)
        {
                p->len= 3;
                p->value.data[0] = (uint8 )((i>>16)&0x000000ff);
                p->value.data[1] = (uint8 )((i>>8)&0x000000ff);
                p->value.data[2] = (uint8 )(i&0x000000ff);
        }

        else if(0x80000000 > i)
        {
                p->len= 4;
                p->value.data[0] = (uint8 )((i>>24)&0x000000ff);
                p->value.data[1] = (uint8 )((i>>16)&0x000000ff);
                p->value.data[2] = (uint8 )((i>>8)&0x000000ff);
                p->value.data[3] = (uint8 )(i&0x000000ff);
        }
        else
        {
                p->len= 5;
                p->value.data[0] = 0;
                p->value.data[1] = (uint8 )((i>>24)&0x000000ff);
                p->value.data[2] = (uint8 )((i>>16)&0x000000ff);
                p->value.data[3] = (uint8 )((i>>8)&0x000000ff);
                p->value.data[4] = (uint8 )(i&0x000000ff);
        }
}
*/

/* 从ASN.1读取utc，len=8 */
void asn1_readUtcTime(UTC_TIME *utc, const tAsn1Datan *p)
{
    uint32        tmp_uint32;
    const uint32 *p_uint32;

    p_uint32      = (const uint32 *)&p->value.data[0];
    utc->utc_secs = htonl_86(*p_uint32);
    p_uint32      = (const uint32 *)&p->value.data[4];
    tmp_uint32    = htonl_86(*p_uint32);

    utc->fraction = (tmp_uint32 >> 8);
    utc->qflags   = tmp_uint32 & 0xff;
}

/*
// 将utc写入ASN.1，len=8
void  asn1_writeUtcTime(UTC_TIME * utc, tAsn1Data * p)
{
        uint32 u;
        STRUCT_32_TO_8* value_32_to_8_pt;

        p->len = 8;
        p->value.data[0] = utc->utc_secs;

        u = utc->fraction;
        value_32_to_8_pt= (STRUCT_32_TO_8*)&p->value.data[1];
        value_32_to_8_pt->value_h1 = (uint8)(u >> 16)&0xff;
        value_32_to_8_pt->value_h2 = (uint8)(u >> 8)&0xff;
        value_32_to_8_pt->value_l1 = (uint8)u&0xff;
        value_32_to_8_pt->value_l2 = (uint8)(utc->qflags)&0xff;
}
*/

/* 将utc写入ASN.1，len=8 */
// check_tag_flag  检查TAG标志
int8 asn1_writeUtcTimen(UTC_TIME *utc, tAsn1Datan *p, int8 check_tag_flag)
{
    uint32 u;

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 24;
        return FALSE;
    }

    if (p->len != 8)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 31;
        return FALSE;
    }
    if (check_tag_flag == TRUE)
    {
        if (p->tag != 0x91)
        {
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_err_tag          = p->tag;  // 出错的tag
            tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 32;
            return FALSE;
        }
    }

    p->value.data[0] = (uint8)((utc->utc_secs >> 24) & 0x000000ff);
    p->value.data[1] = (uint8)((utc->utc_secs >> 16) & 0x000000ff);
    p->value.data[2] = (uint8)((utc->utc_secs >> 8) & 0x000000ff);
    p->value.data[3] = (uint8)(utc->utc_secs & 0x000000ff);

    u = utc->fraction;

    p->value.data[4] = (uint8)(u >> 16) & 0xff;
    p->value.data[5] = (uint8)(u >> 8) & 0xff;
    p->value.data[6] = (uint8)u & 0xff;
    p->value.data[7] = (uint8)(utc->qflags) & 0xff;
    return TRUE;
}

/* 将8位数据进行32位对齐，不足补零 */
/* 输入32位缓存区，8位缓存区，8位数据的长度*/
int asn1_buff8to32(int *pbuf32, char *pBuff8, int datalen)
{
    int   len, n, j, k, i;
    uint8 u8Data;

    len = (3 + datalen) / 4;

    for (n = 0, j = 0; j < len; j++)
    {
        pbuf32[j] = 0;

        for (k = 0, i = 32; k < 4; k++)
        {
            i -= 8;
            u8Data = pBuff8[n] & 0xff;
            pbuf32[j] |= (u8Data << i);

            if (datalen <= ++n)
            {
                for (; k < 4; k++)
                {
                    pbuf32[j] |= 0;
                }
            }
        }
    }
    // 32位数据长度
    return (char)len;
}
/*
//写入Str类型的数据
void  asn1_writeStr(tAsn1Datan * p,char *pBuff8, uint8 datalen)
{
        if (p->len<datalen)
        {
                datalen = p->len;
        }

        memcpy(p->value.str,pBuff8,datalen);


}


// 将FLOAT32写入ASN.1，len=5
void  asn1_writeFloat(float32 f, tAsn1Data * p)
{
        uint32 u;
        uint32 *p_uint32;
        STRUCT_32_TO_8* value_32_to_8_pt;

        p_uint32 = (uint32 *)&f;
        u=*p_uint32;

        p->len = 5;
        p->LOrS= 8;

        value_32_to_8_pt = (STRUCT_32_TO_8*)&p->value.data[0];
        value_32_to_8_pt->value_h1 = (uint8)(u >> 24);
        value_32_to_8_pt->value_h2 = (uint8)(u >> 16);
        value_32_to_8_pt->value_l1 = (uint8)(u >> 8);
        value_32_to_8_pt->value_l2 = (uint8)u;

}
*/
// 将FLOAT32写入ASN.1，len=5
int8 asn1_writeFloatn(float32 f, tAsn1Datan *p)
{
    uint32          u;
    uint32         *p_uint32;
    STRUCT_32_TO_8 *value_32_to_8_pt;

    if (p == NULL)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 41;
        return FALSE;
    }
    if (p->tag != 0x87)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_err_tag          = p->tag;  // 出错的tag
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 42;
        return FALSE;
    }

    p_uint32 = (uint32 *)&f;
    u        = *p_uint32;
    if (p->len != 5)
    {
        tools_monitor_run_inf.Main_Ctrl_inf_dis_inter.GoosePub_tag_err_location = 43;
        return FALSE;
    }

    p->value.data[1]           = 0x08;
    value_32_to_8_pt           = (STRUCT_32_TO_8 *)&p->value.data[1];
    value_32_to_8_pt->value_h1 = (uint8)(u >> 24);
    value_32_to_8_pt->value_h2 = (uint8)(u >> 16);
    value_32_to_8_pt->value_l1 = (uint8)(u >> 8);
    value_32_to_8_pt->value_l2 = (uint8)u;

    return TRUE;
}

/*
// 将4字节模拟量数值不经处理直接写入ASN.1，len=5
void  asn1_writeFloat32(uint8 *pbuf, tAsn1Data * p)
{
        STRUCT_32_TO_8* value_32_to_8_pt;

        p->len = 5;
        p->LOrS= 8;
        value_32_to_8_pt= (STRUCT_32_TO_8*)&p->value.data[0];
        value_32_to_8_pt->value_h1 = pbuf[3];
        value_32_to_8_pt->value_h2 = pbuf[2];
        value_32_to_8_pt->value_l1 = pbuf[1];
        value_32_to_8_pt->value_l2 = pbuf[0];
}


// 将4字节模拟量数值不经处理直接写入ASN.1，len=5
void  asn1_writeFloat32n(uint8 *pbuf, tAsn1Datan * p)
{
        STRUCT_32_TO_8* value_32_to_8_pt;

        p->len = 5;
        value_32_to_8_pt= (STRUCT_32_TO_8*)&p->value.data[0];
        value_32_to_8_pt->value_h1 = pbuf[3];
        value_32_to_8_pt->value_h2 = pbuf[2];
        value_32_to_8_pt->value_l1 = pbuf[1];
        value_32_to_8_pt->value_l2 = pbuf[0];
}

*/

/******************************************************
ASN.1值与字符串比较
   buff:         指向ASN.1的tag
         str:          等比较的字符串
返回：0=相同，否则不同
******************************************************/
int32 asn1_compareAsn1Key(const void *buff, const char *str)
{
    const tAsn1Datan                      *p;
    const tAsn1Datan_transfer_code_struct *p_transfer_code;
    uint8                                  dlen;
    uint8                                  str_offset;

    str_offset = 0;
    p          = (const tAsn1Datan *)buff;
    if ((uint8)str[0] > 127)
    {  // 字符串多1个0x81转移码
        p_transfer_code = (const tAsn1Datan_transfer_code_struct *)buff;
        dlen            = p_transfer_code->len;
        str_offset      = 1;
    }
    else
    {
        dlen = p->len;
    }
    if (dlen != (uint8)str[0])
    {
        return -1;
    }

    while (0 != dlen)
    {
        dlen--;
        if (str[dlen + 1] != p->value.str[dlen + str_offset])
            return -1;
    }

    return (dlen);
}

/******************************************************
ASN.1值与字符串比较
   buff:         指向ASN.1的tag
         str:          等比较的字符串
返回：0=相同，否则不同
******************************************************/
int32 asn1_compareAsn1Key_qd(const void *buff, const char *str)
{
    const tAsn1Datan                      *p;
    const tAsn1Datan_transfer_code_struct *p_transfer_code;
    uint8                                  dlen;
    uint8                                  str_offset;

    str_offset = 0;
    p          = (const tAsn1Datan *)buff;
    if ((uint8)str[0] > 127)
    {  // 字符串多1个0x81转移码
        p_transfer_code = (const tAsn1Datan_transfer_code_struct *)buff;
        dlen            = p_transfer_code->len;
        str_offset      = 1;
    }
    else
    {
        dlen = p->len;
    }
    if (dlen != (uint8)str[0])
    {
        return -1;
    }

    while (0 != dlen)
    {
        dlen--;
        if (str[dlen + 1] != p->value.str[dlen + str_offset])
            return -1;
    }

    return (dlen);
}