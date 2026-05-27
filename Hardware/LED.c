#include "stm32f10x.h"                  // Device header
#include "LED.h"

void LED_Init(LED_TypeDef *LED_Structure){
	
	RCC_APB2PeriphClockCmd(LED_Structure->GPIO_Clk,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = LED_Structure->LED_Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LED_Structure->GPIOx,&GPIO_InitStructure);
	
	GPIO_ResetBits(LED_Structure->GPIOx,LED_Structure->LED_Pin);
}

void LED_ON(LED_TypeDef *LED_Structure){
	GPIO_SetBits(LED_Structure->GPIOx,LED_Structure->LED_Pin);
}
void LED_OFF(LED_TypeDef *LED_Structure){
	GPIO_ResetBits(LED_Structure->GPIOx,LED_Structure->LED_Pin);
}

void LED_Turn(LED_TypeDef *LED_Structure){
	if((GPIO_ReadOutputDataBit(LED_Structure->GPIOx,LED_Structure->LED_Pin) == Bit_SET)){
	LED_OFF(LED_Structure);
	}
	else{
	LED_ON(LED_Structure);
	}

}


