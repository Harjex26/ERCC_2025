#ifndef __UART_H_
#define __UART_H_
#include <REGX51.H>
#include <stdio.h>

sbit LED=P1^2;
sbit Attack=P2^2;

#define MAX_SPEEDL 200
#define MAX_SPEEDR 200
#define MIN_SPEEDL 200
#define MIN_SPEEDR 200

enum
{
	Stop=1,
	Go,
	Back,
	Right,
	Left,
};

extern unsigned char Current_mode;
extern unsigned int attack_tick,attack_CD;

void Uart_Init(void);

#endif
