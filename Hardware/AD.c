#include "stm32f10x.h"                  // Device header

void AD_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 |GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
	ADC_InitStructure.ADC_ExternalTrigConv = ;
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent; //
	ADC_InitStructure.ADC_NbrOfChannel = 2 ; //通道数量
	ADC_InitStructure.ADC_ScanConvMode = ENABLE; //扫描模式
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE; //连续转换
	
	ADC_Init(ADC1,ADC_InitStructure);
	ADC_RegularChannelConfig(ADC1,)
}
