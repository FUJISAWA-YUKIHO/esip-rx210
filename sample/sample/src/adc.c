/*
 * adc.c
 *
 *  Created on: 2018/08/01
 *      Author: a0102067
 */
#include "iodefine.h"
#include "vect.h"
int adc;

void main(void)
{
	PORT1.PODR.BYTE = 0xE0;	// LED0～LED2の初期化
	PORT1.PDR.BYTE = 0xE0;

	SYSTEM.PRCR.WORD = 0xA502;	// レジスタプロテクト解除
	MSTP(S12AD) = 0;		// 12bitADモジュールストップ解除
	SYSTEM.PRCR.WORD = 0xA500;	// レジスタプロテクト設定

	PORT4.PMR.BIT.B0 = 1;	// P40周辺機能端子
	MPC.PWPR.BIT.B0WI = 0;	// PWPR.PFSWEライトプロテクト解除
	MPC.PWPR.BIT.PFSWE = 1;	// PFSライトプロテクト解除
	MPC.P40PFS.BIT.ASEL = 1;	// P40 アナログ端子(AN000)で使用
	MPC.PWPR.BIT.PFSWE = 0;	// PFSライトプロテクト設定
	MPC.PWPR.BIT.B0WI = 1;	// PWPR.PFSWEライトプロテクト設定

	S12AD.ADANSA.BIT.ANSA0 = 1 ;	// AN000選択
	S12AD.ADCSR.WORD = 0x5000 ;	// 割り込み許可,連続スキャン

	IPR(S12AD,S12ADI0) = 15 ;		// 割り込みレベル設定
	IEN(S12AD,S12ADI0) = 1 ;		// 割り込み許可

	S12AD.ADCSR.BIT.ADST = 1 ;		// A/D変換開始

	while( 1 ){
		if(PORT3.PIDR.BIT.B1 == 0)
			S12AD.ADCSR.BIT.ADST = 1 ;		// A/D変換開始
		else
			S12AD.ADCSR.BIT.ADST = 0 ;		// A/D変換停止
	}
}

#pragma interrupt Excep_S12AD0_S12ADI0(vect=102)
void Excep_S12AD0_S12ADI0(void)
{
	 adc = S12AD.ADDR0;	// 結果の読み出し
}
