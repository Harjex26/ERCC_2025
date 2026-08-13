#include "motor.h"

sbit left=P1^0;
sbit right=P1^3;

unsigned char Motor_counter=0;
unsigned int speedleft=1382,speedright=1382;	//1382*1.08507=1.5ms
unsigned char speed_H=0xff;
unsigned char speed_L=0x00;
int Rv=Rv_zero,Lv=Lv_zero;
int ctrl_flag=0;
void InitTimer0(void)
{
	TMOD |= 0x01;
	TH0 = 0x0DC;
	TL0 = 0x00;
	EA  = 1;
	ET0 = 1;
	TR0 = 0;
	PT0 = 1;
	P1  = 0xff;
}
void Timer1Interrupt(void) interrupt 1
{
	speedleft=1382+Lv;
	speedright=1382-Rv;	
	TH0=speed_H;					
	TL0=speed_L;	
	ctrl_flag++;
	if(ctrl_flag>=100)
	{
		Rv=Rv_zero;
		Lv=Lv_zero;
	}
	/*¶æ»ú¿ØÖÆ*/
	Motor_counter++;									
	if(Motor_counter>7)Motor_counter=0;
	switch(Motor_counter)
	{
		case 0:						
			speed_H=0xf1;			
			speed_L=0x9a;
			left=1;
		break;
		case 1:						
		case 2:						
		case 3:
			speed_H=(0xffff-speedright)>>8;
			speed_L=(0xffff-speedright)&0x00ff;
			left=0;
		break;
		case 4:							
			speed_H=0xf1;
			speed_L=0x9a;
			right=1;
		break;
		case 5:							
		case 6:	
		case 7:			
			speed_H=(0xffff-speedleft)>>8;
			speed_L=(0xffff-speedleft)&0x00ff;
			right=0;
		break;
		default:break;	
	}
}

