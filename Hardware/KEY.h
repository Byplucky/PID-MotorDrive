#ifndef __KEY_H__
#define __KEY_H__
#include "stm32f10x.h"                  // Device header
#include<stdint.h>

#include "stm32f10x.h"                  // Device header
#include "Delay.h"

void Key_Init(void);
uint8_t Key_GetNum(void);
uint8_t Key_GetState(void);
void Key_Tick(void);


#endif
