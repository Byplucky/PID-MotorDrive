#include "stm32f10x.h"                  // Device header

volatile uint16_t AD_Value[]={0,0,0,0};

#define AD_DEADZONE 120   // 死区阈值，低于此值当作 0（变阻器到底有残余值）

/* @brief: 读取某通道经一阶低通滤波 + 死区处理后的值
  *@arg: ch —— AD_Value 数组下标 0~3
  *@retval: 滤波后的 ADC 值，落在死区内返回 0
*/
uint16_t AD_GetFiltered(uint8_t ch){
	static uint16_t filtered[4] = {0};
	filtered[ch] = (filtered[ch] * 3 + AD_Value[ch]) / 4;  // 新值权重 1/4
	if(filtered[ch] < AD_DEADZONE){
		return 0;
	}
	return filtered[ch];
}

void AD_Init(void){
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	//配置ADC时钟12MHZ
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1 |GPIO_Pin_2 | GPIO_Pin_3  ;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 ;
	
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_1,1,ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC1,ADC_Channel_2,2,ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC1,ADC_Channel_3,3,ADC_SampleTime_55Cycles5);
	ADC_RegularChannelConfig(ADC1,ADC_Channel_8,4,ADC_SampleTime_55Cycles5);
	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right; //对齐模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; //触发源
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent; //
	ADC_InitStructure.ADC_NbrOfChannel = 4 ; //通道数量
	ADC_InitStructure.ADC_ScanConvMode = ENABLE; //扫描模式
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE; //连续转换
	
	ADC_Init(ADC1,&ADC_InitStructure);
	
	DMA_InitTypeDef DMA_InitStructure;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t) &ADC1->DR;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord; //源地址数据大小16位
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable; //是否递增
	DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)AD_Value;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_BufferSize = 4; //缓冲区大小，数据个数 决定采样多少轮数据
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC ; //传输方向 外设到内存
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Circular; //传输模式，是否重新开始
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium; //优先级
	DMA_Init(DMA1_Channel1,&DMA_InitStructure);
	
	ADC_Cmd(ADC1,ENABLE);
	ADC_DMACmd(ADC1,ENABLE);
	DMA_Cmd(DMA1_Channel1,ENABLE);
	
	/*ADC上电后校准*/
	ADC_ResetCalibration(ADC1); //重置校准寄存器
	while(ADC_GetResetCalibrationStatus(ADC1) == SET); //等待重置完成
	ADC_StartCalibration(ADC1); //开始校准
	while(ADC_GetCalibrationStatus(ADC1) == SET); //等待校准完成
	ADC_SoftwareStartConvCmd(ADC1,ENABLE); //启动转换

}
/*
void AD_GetVal(void){
	DMA_Cmd(DMA1_Channel1,DISABLE);
	DMA_SetCurrDataCounter(DMA1_Channel1,2);
	DMA_Cmd(DMA1_Channel1,ENABLE);
	while (DMA_GetFlagStatus(DMA1_FLAG_TC1) == RESET);
	DMA_ClearFlag(DMA1_FLAG_TC1);
}
*/
