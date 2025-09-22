/*
 * dac.c
 *
 *  Created on: 2018/08/01
 *      Author: a0102067
 */
#include "iodefine.h"
#include "vect.h"
#include <mathf.h>

#define pai 3.142592

void initDAC(void);
void initCMT(void);

void main(void)
{
	SYSTEM.PRCR.WORD = 0xA502;	// レジスタプロテクト設定
	initDAC();
	initCMT();
	while(1);
}

void initDAC(void)
{
	MSTP(DA) = 0;		// DAモジュールストップ解除

	PORT0.PMR.BIT.B3 = 1;	// P03周辺機能端子
	PORT0.PMR.BIT.B5 = 1;	// P05周辺機能端子

	MPC.PWPR.BIT.B0WI = 0;	// PWPR.PFSWEライトプロテクト解除
	MPC.PWPR.BIT.PFSWE = 1;	// PFSライトプロテクト解除

	MPC.P03PFS.BIT.ASEL = 1;	// P03 アナログ端子(DA0)で使用
	MPC.P05PFS.BIT.ASEL = 1;	// P05 アナログ端子(DA0)で使用

	DA.DACR.BYTE  = 0xE0 ;	// DA0,DA1選択動作開始
}

void initCMT(void)
{
	MSTP(CMT0) = 0;
	CMT0.CMCR.WORD = 0x40;	//CMI enable
	CMT0.CMCOR = 10000-1;
	CMT.CMSTR0.BIT.STR0 = 1;	//count start
	IR(CMT0,CMI0) = 0;
	IEN(CMT0,CMI0) = 1;
	IPR(CMT0,CMI0) = 15;
}

void Excep_CMT0_CMI0(void)
{
	static int deg = 0;
	short dadata;

	dadata = 512 + (512 * sinf(deg / 180.0 * pai));
	if(dadata > 1024)dadata = 1023;
	if(dadata < 0)dadata = 0;
	DA.DADR0 = dadata;
	deg+=10;
	if(deg>=360) deg = 0;
}
