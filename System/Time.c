#include "stm32f10x.h"                  // Device header

void Time_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
	
	TIM_InternalClockConfig(TIM1); //时钟源来自内部时钟
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 10 - 1; //自动重载值 ARR 中断时间 0.1ms * 10 = 1 ms 
	TIM_TimeBaseInitStructure.TIM_Prescaler = 7200 - 1; //预分频 PSC 72000000/7200 = 10000 HZ  T =0.0001 = 0.1MS
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0 ; //重复计数器决定多少个周期后产生更新事件
	
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStructure);
	
	TIM_ClearFlag(TIM1,TIM_FLAG_Update);//防止初始化后立即产生更新事件，所以先清除标志位
	TIM_ITConfig(TIM1,TIM_IT_Update,ENABLE); //使能中断，触发NVIC
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; //抢占优先级 可以抢占低优先级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority =0 ; //响应优先级 决定中断的执行顺序
	
	NVIC_Init(&NVIC_InitStructure);
	
	TIM_Cmd(TIM1,ENABLE);
	
}
