/*
 * eventlink.c
 *
 *  Created on: 2018/08/03
 *      Author: a0102067
 */

#include "iodefine.h"
#include "vect.h"

void ELCinit(void);
void CMTinit(void);

unsigned short addata;

void main(void)
{
	PORTE.PDR.BYTE = 0xff;
	PORT5.PDR.BYTE = 0x38;
	PORTE.PODR.BYTE = 0x01;

	ELCinit( ) ;			// ELC初期化関数呼び出し
	CMTinit( ) ;			// CMT初期化関数呼び出し
	while(1) ;
}

void ELCinit(void)
{
	MSTP(ELC) = 0;			// ELCモジュールストップ解除
	ELC.ELSR[21].BYTE = 0x1F;	// CMT1コンペアマッチ->ポートE起動
	ELC.PGR2.BYTE = 0xff;
	ELC.PGC2.BIT.PGCO = 2;	// toggle
	ELC.ELCR.BIT.ELCON = 1;		// 全イベントリンク有効
}

void CMTinit(void)
{
	MSTP(CMT0) = 0 ;		// CMTユニットモジュールストップ解除
	CMT1.CMCR.WORD = 0x0003 ;	// 割り込み禁止、PCLK/512
	CMT1.CMCOR = 10000-1 ;		//
	CMT.CMSTR0.BIT.STR1 = 1 ;	// チャネルカウントスタート
}

