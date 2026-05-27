#include "stm32f10x.h"  // 包含 STM32F1 系列标准库头文件
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "Time.h"
#include "KEY.h"
// GPIO 初始化配置函数
uint16_t i;
uint16_t j=0;
uint8_t KeyNum=0;
int main(void)
{
    // 调用我们自己写的 GPIO 初始化配置函数
	OLED_Init();
	Key_Init();
	Time_Init();
	while(1)   
	{	KeyNum = Key_GetNum();
		if(KeyNum == 1){
		KeyNum=0;
		j++;
		}
		if(KeyNum == 2){
		j--;
		KeyNum=0;
		}
		OLED_Printf(0,0,OLED_8X16,"i=%05d",i);
		OLED_Printf(0,16,OLED_8X16,"j=%05d",j);
		OLED_Update();
	}
} 

void TIM1_UP_IRQHandler(void){
	if(TIM_GetITStatus(TIM1,TIM_IT_Update) == SET){
		TIM_ClearITPendingBit(TIM1,TIM_IT_Update);
		Key_Tick();
		i++;
	}
}
