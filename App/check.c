#include "main.h"
#include "tim.h"
#include "cmsis_os.h"
#include "usart.h"
#include <stdio.h>
#include "drv_infrared.h"
#include "check.h"
#include "drv_check.h"
#include "drv_infrared.h"
#include "drv_servo.h"
#include <stdio.h>

uint8_t safe_flag;
int zhuanwan=0;

void StartDefaultTask(void const * argument)
{
  servo_speed_set(100, 60);
	osDelay(500);
  for(;;)                                
  {
		sensor_check();
		sensor_update();
     infrared_update();                                                  
//      servo_speed_set(100,-100);
     printf("%0.2f,%0.2f,%0.2f,%0.2f,%0.2f,%0.2f\r\n",enemy_direction[0],enemy_direction[1],enemy_direction[2],enemy_direction[3],enemy_direction[4],enemy_direction[5]);
    // printf("%d,%d,%d,%d\r\n",infrared_check[0],infrared_check[1],infrared_check[2],infrared_check[3]);
		zhuanwan++;
		osDelay(10);
  }
}



void infrared_update(void){
       
    safe_flag = SAFE;
    uint8_t tick = 0;
	
  infrared_check[LEFT_FORWARD] = HAL_GPIO_ReadPin(infrared_1_GPIO_Port,infrared_1_Pin) == GPIO_PIN_SET?  SAFE: DANGEROUS;
  infrared_check[RIGHT_FORWARD] = HAL_GPIO_ReadPin(infrared_2_GPIO_Port,infrared_2_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
  infrared_check[LEFT_BACK] = HAL_GPIO_ReadPin(infrared_3_GPIO_Port,infrared_3_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
  infrared_check[RIGHT_BACK] = HAL_GPIO_ReadPin(infrared_4_GPIO_Port,infrared_4_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
    
  if( infrared_check[RIGHT_FORWARD]==0||infrared_check[RIGHT_FORWARD]==0)
	{
		servo_speed_set(-100, -100);
		osDelay(500);
		servo_speed_set(-100, 100);
		osDelay(800);
		servo_speed_set(100, 100);
		 safe_flag = DANGEROUS;
	}
	else if(infrared_check[LEFT_BACK]==0||infrared_check[RIGHT_BACK]==0)
	{
		servo_speed_set(100, 100);	
		 safe_flag = DANGEROUS;
	}
	else
	{
  safe_flag = SAFE;
	}
}

int forward_tick=0;
int left_tick=0;
int right_tick=0;

void sensor_update(void)
{
	if(safe_flag ==SAFE)
	{
	if(enemy_direction[2]==1||enemy_direction[5]==1)
	{
//			left_tick=0;
//			right_tick=0;
			forward_tick++;
		  servo_speed_set(100, 60);
		if(forward_tick>=30) 
		{
			forward_tick=30;
			servo_speed_set(-100,-100);
			osDelay(5);
			servo_speed_set(100,100);
		}
	}
  else if(enemy_direction[0]==1||enemy_direction[1]==1)//左转
	{
//		right_tick=0;
		forward_tick=0;
//		left_tick++;
//		if(left_tick<6)
//		{
			servo_speed_set(-100, 100);
			osDelay(300);
//		}
//		else
//		{
//			servo_speed_set(-100,-100);
//			osDelay(300);
//		}
	}
	else if(enemy_direction[3]==1||enemy_direction[4]==1)//右转
	{
//		left_tick=0;
		forward_tick=0;
//		right_tick++;
//		if(right_tick<6)
//		{
			servo_speed_set(100,-100);
			osDelay(300);
//		}
//		else
//		{
//			servo_speed_set(-100, -100);
//			osDelay(300);
//		}
	}
//	else if(enemy_direction[2]==1&&enemy_direction[5]==0)//左转
//	{
//		servo_speed_set(-100, 100);
//	}
//		else if(enemy_direction[5]==1&&enemy_direction[2]==0)//右转
//	{
//		servo_speed_set(100,-100); 
//	}
	else
	{		
		//seek_Mode();
		 
//		if(zhuanwan<=50)
//		{
//			left_tick=0;
//			right_tick=0;
			forward_tick=0;
			servo_speed_set(100,100);
//		}
//		else
//		{
//			servo_speed_set(-50, 50);
//			zhuanwan=0;
//			osDelay(1000);
//		}


	}
	
}
}



void sensor_check()
{
           enemy_direction[LEFT] = HAL_GPIO_ReadPin(sensor_1_GPIO_Port,sensor_1_Pin) == GPIO_PIN_SET?  SAFE: DANGEROUS;
            enemy_direction[LEAD_LEFT] = HAL_GPIO_ReadPin(sensor_2_GPIO_Port,sensor_2_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
           enemy_direction[LF] = HAL_GPIO_ReadPin(sensor_3_GPIO_Port,sensor_3_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
           enemy_direction[RIGHT] = HAL_GPIO_ReadPin(sensor_4_GPIO_Port,sensor_4_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
           enemy_direction[LEAD_RIGHT] = HAL_GPIO_ReadPin(sensor_5_GPIO_Port,sensor_5_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
           enemy_direction[RIGH] = HAL_GPIO_ReadPin(sensor_6_GPIO_Port,sensor_6_Pin) == GPIO_PIN_SET? SAFE : DANGEROUS;
}



void seek_Mode()
{
	servo_speed_set(100,-100); 
	osDelay(500);
}



