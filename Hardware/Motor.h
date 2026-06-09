#ifndef __MOTOR_H__
#define __MOTOR_H__
#include "PWM.h"


#define TB6612_AIN1  GPIO_Pin_4 
#define TB6612_AIN2  GPIO_Pin_5
#define TB6612_STBY  GPIO_Pin_9
void Motor_Init(void);
void Motor_SetSpeed(int16_t speed);
#endif
