/*
 * adc.c
 *
 *  Created on: 2018/08/01
 *      Author: a0102067
 */
void Tempinit(void);
void ADinit(void);

#include "iodefine.h"
#include "vect.h"
int addata;
float temp;

void main(void)
{
	int i ;

	ADinit( ) ;			// A/Dコンバータ初期化関数呼び出し
	Tempinit( ) ;		// 温度センサ初期化関数呼び出し

	for(i=0 ; i<800 ; i++) ;	// PGA動作待ち時間確保(PCLKD=2MHz)
	TEMPS.TSCR.BIT.PGAEN = 1 ;	// PGA動作

	while(1) ;
}

void Tempinit(void)
{
	MSTP(TEMPS) = 0 ;		// 温度センサモジュールストップ解除
	TEMPS.TSCR.BYTE = 0x81 ;	// AVCC0=3.6V、温度センサ動作
}

void ADinit(void)
{
	SYSTEM.PRCR.WORD = 0xa502 ;
	MSTP(S12AD) = 0 ;		// 12bitADモジュールストップ解除

	S12AD.ADANSA.WORD = 0 ;	// チャネル選択なし
	S12AD.ADEXICR.BIT.TSS = 1 ;	// 温度センサ出力をA/D変換
	S12AD.ADCSR.WORD = 0x1200 ;	// 割り込み許可,同期トリガ許可,1サイクルスキャン
	S12AD.ADSTRGR.BIT.TRSA = 0xa ;	// 起動要因＝温度センサ
	S12AD.ADSSTRT = 140 ;	// サンプリングステート=140ステート(70us)

	IPR(S12AD,S12ADI0) = 15 ;
	IEN(S12AD,S12ADI0) = 1 ;
}

#pragma interrupt (Excep_S12AD0_S12ADI0(vect=102))
void Excep_S12AD0_S12ADI0(void)
{
	addata = S12AD.ADTSDR ;	// 温度センサの結果を読み出し
	temp = (addata * 3.3 / 4095 - /*1.375*/1.08) / 0.01046 + 25;
	TEMPS.TSCR.BIT.PGAEN = 1 ;	// PGA動作
}
