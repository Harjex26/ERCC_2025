#ifndef __drv_servo_H
#define __drv_servo_H

#include "main.h"

#define check_enemy_distance  5

// 运动状态枚举，包含四种基本运动模式
typedef enum {
	  STATE_NONE,
    EXERCISE_FORWARD,  // 直行
    EXERCISE_BACKWARD, // 后退
    EXERCISE_TURN_LEFT, // 左转
    EXERCISE_TURN_RIGHT // 右转
} exercise_state;

extern exercise_state current_state;

//设置速度,-100~100
void servo_speed_set(int8_t refspeed_left,int8_t refspeed_right);

#endif
