#include "stm32f10x.h"  // 包含 STM32F1 系列标准库头文件
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "Time.h"
#include "KEY.h"
#include "AD.h"
#include "Encode.h"
#include "PID.h"
#include "RotatingButton.h"
#include "Motor.h"
#include "PID.h"
#include "Uart.h"
// GPIO 初始化配置函数
uint8_t KeyNum=0;
uint8_t SNum=0;
PID_TypeDef PID_Structure = {0};

int main(void)
{
    // 调用我们自己写的 GPIO 初始化配置函数
	RotatBT_Init();
	Key_Init();
	Time_Init();
	OLED_Init();
	Motor_Init();
	AD_Init();
	Encode_Init();
	Uart_Init();
	OLED_Printf(0, 0, OLED_6X8, "Kp:");
	OLED_Printf(52, 0, OLED_6X8, "Lc:");
	OLED_Printf(0, 10, OLED_6X8, "Ki:");
	OLED_Printf(52, 10, OLED_6X8, "RLc:");
	OLED_Printf(0, 20, OLED_6X8, "Kd:");
	OLED_Printf(0, 30, OLED_6X8, "speed:");
	OLED_Printf(0, 40, OLED_6X8, "realspeed:");
	OLED_Printf(0, 50, OLED_6X8, "Out:");
	while(1) 		
	{	
		PID_Structure.Kp = (float)AD_GetFiltered(0) / 4095 * 3;
		PID_Structure.Ki = (float)AD_GetFiltered(1) / 4095 * 2;
		PID_Structure.Kd = (float)AD_GetFiltered(2) / 4095 * 2;
		PID_Structure.Location =(float)AD_Value[3]/ 4095 * 3124 -1562 ;
		KeyNum = Key_GetNum();
		SNum = RtBt_GetNum();
		if(KeyNum == 1){
		PID_Structure.speed =0 ;
		KeyNum=0;
		}
		if(SNum == 1){
			if(PID_Structure.speed <= -100)
			{
				PID_Structure.speed = -100;
			}else
			{	
				PID_Structure.speed -= 10 ;
				SNum=0;
			}
		}else if (SNum == 2){
			if(PID_Structure.speed >= 100)
			{
				PID_Structure.speed = 100;
			}else
			{	
				PID_Structure.speed += 10 ;
				SNum=0;
			}
		}
		Uart_Printf("%f,%f,%f\r\n",PID_Structure.speed,PID_Structure.realspeed,PID_Structure.out);
		OLED_ShowFloatNum(18, 0 ,PID_Structure.Kp, 1, 2, OLED_6X8);
		OLED_ShowFloatNum(68, 0 ,PID_Structure.Location, 4, 1, OLED_6X8);
		OLED_ShowFloatNum(18, 10 ,PID_Structure.Ki, 1, 2, OLED_6X8);
		OLED_ShowFloatNum(68, 10 ,PID_Structure.realLocation, 4, 1, OLED_6X8);
		OLED_ShowFloatNum(18, 20 ,PID_Structure.Kd, 1, 2, OLED_6X8);
		OLED_ShowFloatNum(36, 30, PID_Structure.speed,3,1, OLED_6X8);
		OLED_ShowFloatNum(60, 40, PID_Structure.realspeed, 3,1, OLED_6X8);
		OLED_ShowFloatNum(25, 50, PID_Structure.out, 3,1, OLED_6X8);
		OLED_Update();

		
	}
} 
void TIM1_UP_IRQHandler(void){
 	static uint16_t Count = 0;
	if(TIM_GetITStatus(TIM1,TIM_IT_Update) == SET){
		Count ++ ;
		Key_Tick();
		RtBt_Tick();
		   if(Count > 40){
          // float raw =  Encode_GetSpeed();
           // 一阶低通滤波：旧值占 0.7，新值占 0.3，滤掉测量抖动让波形平滑
            //PID_Structure.realspeed = PID_Structure.realspeed * 0.7f + raw * 0.3f;
			//PID_Incremental_Update(&PID_Structure);
			   PID_PLocation_Update(&PID_Structure);
			Count = 0;
		}
		TIM_ClearITPendingBit(TIM1,TIM_IT_Update);
	}
}




