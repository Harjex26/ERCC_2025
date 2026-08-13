#include "main.h"
#include "tim.h"
#include "drv_infrared.h"

uint8_t infrared_check[4];

uint8_t infrared_detection(void){
    
    uint8_t state = 0;
    
    state |= (infrared_check[LEFT_FORWARD]<<0);
    state |= (infrared_check[RIGHT_FORWARD]<<1);
    state |= (infrared_check[LEFT_BACK]<<2);
    state |= (infrared_check[RIGHT_BACK]<<3);
    return state;
}
