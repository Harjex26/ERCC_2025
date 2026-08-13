#include "uart.h"

#define ATTACK_LENGTH  60000
#define CD_LENGTH      40000

void main()
{
	Uart_Init();
	InitTimer0();
	LED=1;
	Attack=1;
	while(1)
	{	
		if(!Attack) attack_tick++;//¹¥»÷Ê±³¤ÀÛ¼Æ
		if(attack_tick>=ATTACK_LENGTH) //¹¥»÷Ê±³¤´ïµ½ãÐÖµ
		{
			attack_tick=0;
			attack_CD=CD_LENGTH;//¹¥»÷¼ä¸ô
			Attack=1;//Í£Ö¹¹¥»÷
			LED=1;
		}
		else if(attack_CD!=0)
		{
			attack_tick=0;
			attack_CD--;
			Attack=1;//Í£Ö¹¹¥»÷
			LED=1;
		}
	}
}

//ºì ×Ø ºÚ ³È
//5V GND X3 X6
