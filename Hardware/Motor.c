#include "stm32f10x.h"                  // Device header
#include "Motor.h"
#include "PWM.h"


void Motor_Init(void){
	PWM_Init();
 	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = TB6612_AIN1| TB6612_AIN2 |TB6612_STBY;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_ResetBits(GPIOA,TB6612_AIN1| TB6612_AIN2);
	GPIO_SetBits(GPIOA,TB6612_STBY);
}
void Motor_SetSpeed(int16_t speed){
	if(speed >= 0){
		GPIO_SetBits(GPIOA,TB6612_AIN2);
		GPIO_ResetBits(GPIOA,TB6612_AIN1);
		PWM_SetCCR(speed);
		
	}else if(speed < 0)
	{	
		GPIO_ResetBits(GPIOA,TB6612_AIN2);
		GPIO_SetBits(GPIOA,TB6612_AIN1 );
		PWM_SetCCR(-speed);
	}
	}