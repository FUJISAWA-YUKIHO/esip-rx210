/*
 * dtc0.c
 *
 *  Created on: 2018/08/02
 *      Author: a0102067
 */

#include "iodefine.h"
#pragma bit_order left
#pragma unpack
struct dtc{
	union {
		unsigned char BYTE;
		struct {
			unsigned char MD:2;
			unsigned char SZ:2;
			unsigned char SM:2;
		} BIT;
	} MRA;
	union {
		unsigned char BYTE;
		struct {
			unsigned char CHNE:1;
			unsigned char CHNS:1;
			unsigned char DISEL:1;
			unsigned char DTS:1;
			unsigned char DM:2;
		} BIT;
	} MRB;
	void *SAR;
	void *DAR;
	union {
		unsigned short WORD;
		struct {
			unsigned char CRAH;
			unsigned char CRAL;
		} BYTE;
	} CRA;
	unsigned short CRB;
}dtc_cmt0;

void * dtc_table[];

unsigned short sin_10bitDA[500];
/*****************************************************************************/
/* Outline      : initialize for DTC                                         */
/* Description  : Data transfer to DAC. (normal mode)                        */
/*****************************************************************************/
void init_DTC0(void)
{
	IEN(CMT0,CMI0)	= 0;	// CMI0 disable
	DTC.DTCCR.BIT.RRS	= 0;	// Read-skip is disable
	DTC.DTCADMOD.BIT.SHORT	= 0;	// Address mode : full

	dtc_cmt0.MRA.BIT.SM	= 2;	// Source address increase by transfer
	dtc_cmt0.MRA.BIT.SZ	= 1;	// Transfer data size : 16bit
	dtc_cmt0.MRA.BIT.MD	= 0;	// Transfer mode : normal mode
	dtc_cmt0.MRB.BIT.CHNE	= 0;	// Chain Transfer is disable
	dtc_cmt0.MRB.BIT.CHNS	= 0;	// Chain Transfer timing is always.
	dtc_cmt0.MRB.BIT.DISEL	= 0;	// Transfer end interrupt is enable
	dtc_cmt0.MRB.BIT.DTS	= 0;	// Repeat area : destination
	dtc_cmt0.MRB.BIT.DM	= 0;	// Destination address : no change
	dtc_cmt0.SAR	= (void *)sin_10bitDA;	// Source address set
	dtc_cmt0.DAR	= (void *)&DA.DADR1;	// Destination address set
	dtc_cmt0.CRA.WORD	= 360;	// Transfer count : 360 (degree)
	dtc_cmt0.CRB	= 0;	// An unused register in Normal mode (set 0xffff)

	DTC.DTCVBR		= dtc_table;// The beginning of dtc-array set to DTCVBR
	dtc_table[VECT(CMT0,CMI0)] = (void *)&dtc_cmt0; // Address of Transfer infomation for dtc-array
	DTC.DTCCR.BIT.RRS	= 1;	// Read-skip is enable
	DTCE(CMT0,CMI0)	= 1;	// DTC transfer trigger is CMI0
	DTC.DTCST.BIT.DTCST	= 1;	// DTC transfer enable
}

/*****************************************************************************/
/* Outline      : CMT0 compare match interrupt                               */
/* Description  : Register of DTC reset                                      */
/*****************************************************************************/
void Excep_CMTU0_CMT0(void)
{
	IEN(CMT0,CMI0)	= 0;	// Interrput request of CMI0 is disable
	DTC.DTCCR.BIT.RRS	= 0;	// Read-skip is disable
	dtc_cmt0.SAR	= (void *)sin_10bitDA;		// Source address set
	dtc_cmt0.CRA.WORD	= 360;	// Transfer count : 360 (degree)
	DTC.DTCCR.BIT.RRS	= 1;	// Read-skip is enable
	while(DTC.DTCSTS.BIT.ACT == 1);	// Waiting for end of DTC transfer
	DTC.DTCST.BIT.DTCST	= 0;	// DTC transfer disable
	DTCE(CMT0,CMI0)	= 1;	// DTC transfer trigger is set
	DTC.DTCST.BIT.DTCST	= 1;	// DTC transfer enable
	IEN(CMT0,CMI0)	= 1;	// Interrput request of CMI0 is enable
}
