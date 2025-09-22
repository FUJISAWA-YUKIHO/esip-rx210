/*
 * dmac0.c
 *
 *  Created on: 2018/08/02
 *      Author: a0102067
 */

#include "iodefine.h"

/*******************************************************************************
* Outline      : DMAC0 initial setting
* Header       : none
* Function Name: dmac0_init
* Description  : Configure DMAC0 initial setting.
* Arguments    : none
* Return Value : none
*******************************************************************************/
void dmac0_init(void)
{

    IEN(DMAC,DMAC0I) = 0;               /* DMAC0I interrupt request is disabled */
    DMAC0.DMCNT.BYTE = 0x00;            /* Disables DMA transfer */
    ICU.DMRSR0 = 219;                   /* DMAC0 activation source: RXI1 */
    DMAC0.DMAMD.WORD = 0x0080;          /* Destination address update mode: Increment */
                                        /* Source address update mode: Fix */
                                        /* Extended repeat area: Not specified */
    DMAC0.DMTMD.WORD = 0x0001;          /* DMA request source: Interrupts from peripheral modules */
                                        /* Transfer data size: 8 bits */
                                        /* Transfer mode: Normal transfer */
    DMAC0.DMCSL.BYTE = 0x00;            /* At the beginning of transfer, clear the interrupt flag */
                                        /*  of the activation source to 0 */
    DMAC0.DMSAR = (void *)&SCI1.RDR;    /* Source address: SCI1.RDR register */
    DMAC0.DMDAR = (void *)rcvbuf;       /* Destination address: Receive buffer */
    DMAC0.DMCRA = DMAC_CNT;             /* Specifies the number of transfer operations */
    IPR(DMAC,DMAC0I) = 1;               /* DMAC0I interrupt priority level: Level 1 */
    DMAC0.DMINT.BYTE = 0x10;            /* Enables the transfer end interrupt request */
    IEN(DMAC,DMAC0I) = 1;               /* DMAC0I interrupt request is enabled */
    DMAC0.DMCNT.BYTE = 0x01;            /* Enables DMA transfer */

}

/*******************************************************************************
* Outline      : DMAC1 initial setting
* Header       : none
* Function Name: dmac1_init
* Description  : Configure DMAC1 initial setting.
* Arguments    : none
* Return Value : none
*******************************************************************************/
void dmac1_init(void)
{

    IEN(DMAC,DMAC1I) = 0;               /* DMAC1I interrupt request is disabled */
    DMAC1.DMCNT.BYTE = 0x00;            /* Disables DMA transfer */
    ICU.DMRSR1 = 220;                   /* DMAC1 activation source: TXI1 */
    DMAC1.DMAMD.WORD = 0x8000;          /* Destination address update mode: Fix */
                                        /* Source address update mode: Increment */
                                        /* Extended repeat area: Not specified */
    DMAC1.DMTMD.WORD = 0x0001;          /* DMA request source: Interrupts from peripheral modules */
                                        /* Transfer data size: 8 bits */
                                        /* Transfer mode: Normal transfer */
    DMAC1.DMCSL.BYTE = 0x00;            /* At the beginning of transfer, clear the interrupt flag */
                                        /*  of the activation source to 0 */
    DMAC1.DMSAR = (void *)trnbuf;       /* Source address: Transmit buffer */
    DMAC1.DMDAR = (void *)&SCI1.TDR;    /* Destination address: SCI1.TDR register */
    DMAC1.DMCRA = DMAC_CNT;             /* Specifies the number of transfer operations */
    IPR(DMAC,DMAC1I) = 1;               /* DMAC1I interrupt priority level: Level 1 */
    DMAC1.DMINT.BYTE = 0x10;            /* Enables the transfer end interrupt request */
    IEN(DMAC,DMAC1I) = 1;               /* DMAC1I interrupt request is enabled */
    DMAC1.DMCNT.BYTE = 0x01;            /* Enables DMA transfer */

}
