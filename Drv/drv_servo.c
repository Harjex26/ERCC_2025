#include "main.h"
#include "Servo.h"
#include "tim.h"
#include "freertos.h"
#include "cmsis_os.h"
#include "HC_SR04.h"
#include "drv_servo.h"

exercise_state current_state = STATE_NONE;

//…Ë÷√ÀŸ∂»,-100~100
void servo_speed_set(int8_t refspeed1,int8_t refspeed2)
{
    refspeed2=-refspeed2;
    servo_control_left.speed = 10 * (refspeed2 + 100) + 500;
    servo_control_right.speed =  10 * (refspeed1 + 100) + 500;
	  limit_speed();
	  servo_send();
}

