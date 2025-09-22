                                                                          
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                           
                                                                          
/************************************************************************
*
* Device     : RX/RX200/RX210
*
* File Name  : hwsetup.c
*
* Abstract   : Hardware Setup file.
*
* History    : 1.00  (2010-12-17)  [Hardware Manual Revision : 0.10]
*
* NOTE       : THIS IS A TYPICAL EXAMPLE.
*
* Copyright (C) 2010 Renesas Electronics Corporation.
* and Renesas Solutions Corp.
*
************************************************************************/

#include "iodefine.h"
#ifdef __cplusplus
extern "C" {
#endif
extern void HardwareSetup(void);
#ifdef __cplusplus
}
#endif

void HardwareSetup(void)
{
/*	int i;

	SYSTEM.PRCR.WORD = 0xA507;	// プロテクト解除

	SYSTEM.HOCOWTCR2.BYTE = 0x02;	// 7168cyc発振安定期間
	SYSTEM.HOCOCR2.BYTE = 0x00;	// 32MHzを選択
	SYSTEM.HOCOCR.BYTE = 0x00;	// HOCO発振
	for( i=0 ; i<11 ; i++ )  ;	// 350μsの発振待機時間
					// 350μs/125kHz/4cyc=11回
	SYSTEM.OPCCR.BYTE = 0x06;		// 低速動作ﾓｰﾄﾞ1に切り替え
	while( SYSTEM.OPCCR.BIT.OPCMTSF )	// 書き換え完了待ち
		;

	SYSTEM.SCKCR.LONG = 0x65861515;		// クロック分周比設定
	while( SYSTEM.SCKCR.LONG != 0x65861515 )
		;				// 書き換え完了待ち

	*(char *)0x00080200 = 0x00;		// SCKCR3変更手続き
	SYSTEM.SCKCR3.WORD = 0x0100;		// クロック源をHOCOに変更
*/
	int i;

	SYSTEM.PRCR.WORD = 0xA507;	// プロテクト解除
	SYSTEM.HOCOWTCR2.BYTE = 0x03;	// 9216cyc発振安定期間
	SYSTEM.HOCOCR2.BYTE = 0x03;	// 50MHzを選択
	SYSTEM.HOCOCR.BYTE = 0x00;	// HOCO発振
	for( i=0 ; i<11 ; i++ )  ;	// 350μsの発振待機時間
				// 350μs/125kHz/4cyc=11回
	SYSTEM.OPCCR.BYTE = 0;	// 高速動作ﾓｰﾄﾞに切り替え
	while( SYSTEM.OPCCR.BIT.OPCMTSF ) ;	// 書き換え完了待ち

	SYSTEM.SCKCR.LONG = 0x10811101;	// クロック分周比設定
	while( SYSTEM.SCKCR.LONG != 0x10811101 ) ;	// 書き換え完了待ち

	*(char *)0x00080200 = 0x00;	// SCKCR3変更手続き
	SYSTEM.SCKCR3.WORD = 0x0100;	// クロック源をHOCOに変更

}
