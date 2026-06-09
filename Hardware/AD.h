#ifndef __AD_H__
#define __AD_H__

extern volatile uint16_t AD_Value[4];
void AD_Init(void);
uint16_t AD_GetFiltered(uint8_t ch);

#endif 
