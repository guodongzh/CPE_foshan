/******************************************************************************************
// Beijing Sifang Automation Co.,Ltd.
// Building 9,Fourth Avenue,Shangdi Information Industry Base,Haidian District
// (C) Copyright 2009,Beijing
// All Rights Reserved
//
//
// FileName:        pii_commu.h
// Programmer(s):   XiaoZQ ,2009-8-3
// Description:     基本通信函数定义
//
*******************************************************************************************/
#ifndef _PII_ASN1_QD_H_
#define _PII_ASN1_QD_H_ 1

int8   asn1_judge_high_bit_qd(const tAsn1Datan *p);
void   asn1_readIntn_qd(uint32 *i, const tAsn1Datan *p);
uint16 pii_read16_qd(const void *p);

#endif