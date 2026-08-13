#include "main.h"
#include "tim.h"
#include "drv_infrared.h"
#include "drv_check.h"
#include "HC_SR04.h"
#include "math.h"

uint16_t count,test;
float enemy_direction[6] = {0};
float  zero_drift_correction[6][3]={0};

 
