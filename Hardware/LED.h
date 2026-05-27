#ifndef __LED_H__
#define __LED_H__
#include <stdint.h>
#include "stm32f10x.h"                  // Device header

typedef struct{
	uint16_t LED_Pin;
	uint32_t GPIO_Clk;
	GPIO_TypeDef *GPIOx;
}LED_TypeDef;


void LED_Init(LED_TypeDef *LED_Structure);

void LED_ON(LED_TypeDef *LED_Structure);
void LED_OFF(LED_TypeDef *LED_Structure);
void LED_Turn(LED_TypeDef *LED_Structure);

#endif
