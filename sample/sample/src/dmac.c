/*
 * dmac.c
 *
 *  Created on: 2018/08/02
 *      Author: a0102067
 */

#include "iodefine.h"

void initDMAC(void);
void initCMT(void);
void initPORT(void);

unsigned char data[] = {1,2,4,8,0x10,0x20,0x40,0x80};

void main(void)
{
	initPORT();
	initDMAC();

	DMAC.DMAST.BIT.DMST = 1;

	initCMT();

	while(1);
}

void initDMAC(void)
{
    IEN(DMAC,DMAC0I) = 0;			// DMAC0I interrupt request is disabled
    DMAC0.DMCNT.BYTE = 0x00;		// Disables DMA transfer
    ICU.DMRSR0 = 28;				// DMAC1 activation source: CMI0
    DMAC0.DMAMD.WORD = 0x8000;		// Destination address update mode: Fix
                                    // Source address update mode: Increment
                                    // Extended repeat area: Not specified
    DMAC0.DMTMD.WORD = 0x5001;		// DMA request source: Interrupts from peripheral modules
                                    // Transfer data size: 8 bits
                                    // Transfer mode: Repeat transfer
    DMAC0.DMCSL.BYTE = 0x00;		// At the beginning of transfer, clear the interrupt flag
                                    //  of the activation source to 0
    DMAC0.DMSAR = data;				// Source address: Transmit buffer
    DMAC0.DMDAR = (void *)&PORTA.PODR.BYTE;	// Destination address: SCI1.TDR register
    DMAC0.DMCRA = (sizeof data << 16) + sizeof data;	// Specifies the number of transfer operations

    DMAC0.DMCNT.BYTE = 0x01;		// Enables DMA transfer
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
