#include "iodefine.h"

void start_MTU(void);
void init_MTU(void);


void main(void)
{
	int i, j = 0;

	init_MTU();
	start_MTU();
	while(1){
		for(i=0;i<100000;i++);
		MTU4.TGRB = 25*j-1;
		j++;
		if(j>=100) j = 0;
	}
}

void init_MTU(void)
{
    SYSTEM.PRCR.WORD = 0xA502;
    MSTP(MTU4) = 0; 		// Wakeup MTU0
    MTU4.TCR.BIT.TPSC = 3; 	// Counts on PCLK/64
    MTU4.TCR.BIT.CCLR = 1; 	// TCNT4 is cleared by TGRA compare match
    MTU4.TMDR.BIT.MD = 2; 		// PWM mode
    MTU.TOER.BYTE = 0xFF;
    MTU4.TIORH.BIT.IOA = 2; 	// (initial:Low) -> (CompareMatch:High)
    MTU4.TIORH.BIT.IOB = 5; 	// (initial:High) -> (CompareMatch:Low)
    MTU4.TGRA = 25*100-1; 		// count is 25MHz*100μs-1
    MTU4.TGRB = 25*100*0.3-1; 	// PWM duty is 30%
    MPC.PWPR.BYTE = 0x00;		// プロテクト解除
    MPC.PWPR.BYTE = 0x40;		//
    MPC.PA0PFS.BYTE = 0x01;	// PA0→ MTIOC4A
    PORTA.PMR.BIT.B0 = 1;		//
}

void start_MTU(void)
{
    MTU.TSTR.BIT.CST4 = 1; 	// Count start
}
