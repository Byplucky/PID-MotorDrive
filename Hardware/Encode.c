#include "stm32f10x.h"                  // Device header


/* @brief: TIM3 编码器模式初始化
  *@arg: 无
*/
void Encode_Init(void){
	/*开启GPIOA和TIM3的是时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);  
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);
	
	/*初始化GPIO*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU ; 
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM3);//指定内部时钟源
	
	/*初始化时基单元*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1 ; //不分频
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up ; //向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 65536 -1; // 预载重装值 ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1 ; //预分频 PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;//重复计数器
	
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);
	
	/*初始化输入捕获*/
	TIM_ICInitTypeDef TIM_ICInitStrcture;
	TIM_ICStructInit(&TIM_ICInitStrcture);
	TIM_ICInitStrcture.TIM_Channel = TIM_Channel_1;
	TIM_ICInitStrcture.TIM_ICFilter = 0x0f; //滤波
	TIM_ICInitStrcture.TIM_ICPolarity = TIM_ICPolarity_Rising; //上升沿
	TIM_ICInitStrcture.TIM_ICPrescaler =  TIM_ICPSC_DIV1; //不分频
	
	TIM_ICInit(TIM3,&TIM_ICInitStrcture);
	TIM_ICInitStrcture.TIM_Channel = TIM_Channel_2;
	TIM_ICInit(TIM3,&TIM_ICInitStrcture);
	
	TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Rising);
	
	TIM_Cmd(TIM3, ENABLE);
}

 int16_t Encode_GetSpeed(void){
	 int16_t Temp;
	 Temp = TIM_GetCounter(TIM3);
	 TIM_SetCounter(TIM3,0);
	 return Temp;
}
