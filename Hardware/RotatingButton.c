#include "stm32f10x.h"                  // Device header

uint8_t S_Num = 0;

void RotatBT_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
}

uint8_t RtBt_GetNum(void)
{
	uint8_t Temp;			//定义一个临时变量用于中转
	if (S_Num)			//如果全局变量的键码不为0
	{
		/*这3句的目的是，实现读取键码并读后清零的效果*/
		Temp = S_Num;		//先把键码存入临时变量
		S_Num = 0;		//键码清零
		return Temp;		//返回临时变量，return语句执行后，函数直接结束
	}
	return 0;	
				
}


void RtBt_Tick(void)
{
		static uint8_t last_s1 = 1;
		static uint8_t last_s2 = 1;
		static uint8_t i = 0;
		uint8_t s1 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14);
		uint8_t s2 = GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_15);
		if(i > 0){
			i--;
		} else if(last_s1 == 1 && s1 == 0){
			//S1下降前已稳定的 S2 值，比当前 S2 更可靠
			if(last_s2 == 1){ 
				S_Num = 1; 
			}
			else{ 
				S_Num = 2;  
			}
			i = 20;
		}
		last_s1 = s1;
		last_s2 = s2;
}
