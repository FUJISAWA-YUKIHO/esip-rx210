/*
 * elc.c
 *
 *  Created on: 2018/08/03
 *      Author: a0102067
 */

#include "iodefine.h"
#include "vect.h"

void ELCinit(void);
void CMTinit(void);
void ADinit(void);

unsigned short addata;

void main(void)
{
	ADinit( ) ;			// A/Dコンバータ初期化関数呼び出し
	ELCinit( ) ;			// ELC初期化関数呼び出し
	CMTinit( ) ;			// CMT初期化関数呼び出し
	while(1) ;
}

void ELCinit(void)
{
	MSTP(ELC) = 0;			// ELCモジュールストップ解除
	ELC.ELSR[15].BYTE = 0x1F;	// CMT1コンペアマッチ→12ビットA/D起動
	ELC.ELCR.BIT.ELCON = 1;		// 全イベントリンク有効
}

void CMTinit(void)
{
	MSTP(CMT0) = 0 ;		// CMTユニットモジュールストップ解除
	CMT1.CMCR.WORD = 0x0003 ;	// 割り込み禁止、PCLK/512
	CMT1.CMCOR = 1000-1 ;		// 約４秒(PCLK=125kHz:LOCO使用)
	CMT.CMSTR0.BIT.STR1 = 1 ;	// チャネルカウントスタート
}

void ADinit(void)
{
	MSTP(S12AD) = 0 ;		// 12bitADモジュールストップ解除
	S12AD.ADANSA.BIT.ANSA0 = 1 ;	// AN000選択
	S12AD.ADCSR.WORD = 0x1200 ;	// 割り込み許可,同期トリガ許可,1サイクルスキャン
	S12AD.ADSTRGR.BIT.TRSA = 9;	// 起動要因=ELC

	IPR(S12AD,S12ADI0) = 15 ;
	IEN(S12AD,S12ADI0) = 1 ;
}


void Excep_S12AD_S12ADI0(void)
{
	addata = S12AD.ADDR0 ;	// 変換結果の読み出し
}
