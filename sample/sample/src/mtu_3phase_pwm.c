
#include "iodefine.h"
#include "vect.h"
#include <mathf.h>

void init_MTU_PWM(void);
void start_MTU(void);
void init_MTU_Excep(void);

void main(void)
{
	init_MTU_PWM();
	init_MTU_Excep();

	PORTB.PDR.BYTE = 0xff;	//PWMに無関係なLEDを消灯
	PORTE.PDR.BYTE = 0xff;

	PORT5.PDR.BYTE = 0x3f;

	start_MTU();

	while(1);
}

void init_MTU_PWM(void)
{
  MSTP(MTU3) = 0; 		// Wakeup MTU3
  MTU3.TCR.BIT.TPSC = 0x0; 	// Counts on PCLK/1
  MTU4.TCR.BIT.TPSC = 0x0;
  MTU3.TCNT = 25*4; 		// Initialization of the 16bit counter
  MTU4.TCNT = 0; 			// 25MHz*4μs
  MTU.TCDR = 25*400/2; 		// half the PWM carrier cycle
  MTU.TCBR = 25*400/2;
  MTU3.TGRA = 25*400/2+25*4; 	// half the PWM carrier cycle + Dead time
  MTU3.TGRC = 25*400/2+25*4;
  MTU4.TGRB = (25*400/2)*0.1; 	// duty is 10%
  MTU4.TGRD = (25*400/2)*0.1;
  MTU.TDDR = 25*4; 		// Dead time set
  MTU3.TMDR.BIT.MD  = 0xf; 	// Set PWM mode 3
  MTU3.TMDR.BIT.BFA = 1; 		// Buffer is enabled
  MTU3.TMDR.BIT.BFB = 1;
  MTU.TOER.BYTE = 0xff; 		// output is enabled
  PORTB.PMR.BYTE = 0xc0;	// PB6,PB7はMTU2
  PORTE.PMR.BYTE = 0x1e;	// PE2,PE2,PE3,PE4はMTU2
  MPC.PWPR.BYTE = 0x00;	// プロテクト解除
  MPC.PWPR.BYTE = 0x40;	//
  MPC.PB6PFS.BYTE = 0x01;	// PB6→ MTIOC3D
  MPC.PB7PFS.BYTE = 0x01;	// PB7→ MTIOC3B
  MPC.PE1PFS.BYTE = 0x01;	// PE1→ MTIOC4C
  MPC.PE2PFS.BYTE = 0x01;	// PE2→ MTIOC4A
  MPC.PE3PFS.BYTE = 0x01;	// PE3→ MTIOC4B
  MPC.PE4PFS.BYTE = 0x01;	// PE4→ MTIOC4D
}


void start_MTU(void)
{
  // Count Start
  MTU.TSTR.BYTE = 0xC0;
}

void init_MTU_Excep(void)
{
  //TGIEA of MTU3 interrupt is enabled
  MTU3.TIER.BIT.TGIEA = 1;

  //TGIEA of MTU3 interrupt is enabled
  IEN(MTU3,TGIA3) = 1;

  //TGIEA of MTU3 interrupt priority level is 1
  IPR(MTU3,TGIA3) = 1;
}

#define pai 3.141592
// MTU3 TGIA3
void Excep_MTU3_TGIA3(void)
{
  static int deg;
  float u, v, w;

  deg++;
  if( deg >= 36000) {//
		deg = 1;    //
  }
  u = deg;
  u = (25*400/2/2) + ((25*400/2/2-25*4) * sinf(u / 18000.0 * pai));
  v = deg + 12000;
  if(v >= 36000) v -= 36000;
  v = (25*400/2/2) + ((25*400/2/2-25*4) * sinf(v / 18000.0 * pai));
  w = deg + 24000;
  if(w >= 36000) w -= 36000;
  w = (25*400/2/2) + ((25*400/2/2-25*4) * sinf(w / 18000.0 * pai));
  MTU3.TGRD = u;
  MTU4.TGRC = v;
  MTU4.TGRD = w;
}

