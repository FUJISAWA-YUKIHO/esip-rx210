/***********************************************************************/
/*                                                                     */
/*  FILE        : Main.c                                   */
/*  DATE        :Tue, Oct 31, 2006                                     */
/*  DESCRIPTION :Main Program                                          */
/*  CPU TYPE    :                                                      */
/*                                                                     */
/*  NOTE:THIS IS A TYPICAL EXAMPLE.                                    */
/*                                                                     */
/***********************************************************************/
//#include "typedefine.h"
#ifdef __cplusplus
//#include <ios>                        // Remove the comment when you use ios
//_SINT ios_base::Init::init_cnt;       // Remove the comment when you use ios
#endif

void main(void);
#ifdef __cplusplus
extern "C" {
void abort(void);
}
#endif

#include "iodefine.h"
void main(void)
{
	int i;
	PORTA.PODR.BYTE = 0xFF;
	PORTA.PDR.BYTE = 0xFF;
	while(1)	{
		for( i=0 ; i<10000 ; i++ )	;
		PORTA.PODR.BYTE += 1;
	}
}

#ifdef __cplusplus
void abort(void)
{

}
#endif
