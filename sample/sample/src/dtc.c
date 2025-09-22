/*
 * dtc.c
 *
 *  Created on: 2018/08/02
 *      Author: a0102067
 */

#include "iodefine.h"
#include "dtc.h"
#include "vect.h"

void initDTC(void);
void initCMT(void);
void initPORT(void);

unsigned char data[] = {1,2,4,8,0x10,0x20,0x40,0x80};
struct dtc dtc_cmt0;
#pragma section DTC
void *dtc_table[30];
#pragma section

void main(void)
{
	initPORT();
	initDTC();
	initCMT();

	while(1);
}

void initDTC(void)
{
	DTC.DTCCR.BIT.RRS	= 0;	// Read-skip is disable
	DTC.DTCADMOD.BIT.SHORT	= 0;	// Address mode : full

	dtc_cmt0.MRA.BIT.SM	= 2;	// Source address increase by transfer
	dtc_cmt0.MRA.BIT.SZ	= 0;	// Transfer data size : 8bit
	dtc_cmt0.MRA.BIT.MD	= 1;	// Transfer mode : repeat mode
	dtc_cmt0.MRB.BIT.CHNE	= 0;	// Chain Transfer is disable
	dtc_cmt0.MRB.BIT.CHNS	= 0;	// Chain Transfer timing is always.
	dtc_cmt0.MRB.BIT.DISEL	= 0;	// Transfer end interrupt is disable
	dtc_cmt0.MRB.BIT.DTS	= 1;	// Repeat area : source
	dtc_cmt0.MRB.BIT.DM	= 0;	// Destination address : no change
	dtc_cmt0.SAR	= (void *)data;	// Source address set
	dtc_cmt0.DAR	= (void *)&PORTA.PODR.BYTE;	// Destination address set
	dtc_cmt0.CRA.WORD	= (sizeof data << 8) + sizeof data;	// Transfer count : 8
	dtc_cmt0.CRB	= 0;	// An unused register in Normal mode (set 0xffff)

	DTC.DTCVBR		= dtc_table;// The beginning of dtc-array set to DTCVBR
	dtc_table[VECT(CMT0,CMI0)] = (void *)&dtc_cmt0; // Address of Transfer infomation for dtc-array
	DTC.DTCCR.BIT.RRS	= 1;	// Read-skip is enable
	DTCE(CMT0,CMI0)	= 1;	// DTC transfer trigger is CMI0
	DTC.DTCST.BIT.DTCST	= 1;	// DTC transfer enable
}

void initCMT(void)
{
	MSTP(CMT0) = 0;
	CMT0.CMCR.WORD = 0x43;	//CMI enable
	CMT0.CMCOR = 10000-1;
	CMT.CMSTR0.BIT.STR0 = 1;	//count start
	IR(CMT0,CMI0) = 0;
	IEN(CMT0,CMI0) = 1;
}

void initPORT(void)
{
	PORTA.PODR.BYTE = 0xFF;
	PORTA.PDR.BYTE = 0xFF;
}

