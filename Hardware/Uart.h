#ifndef __UART_H__
#define __UART_H__

void Uart_Init(void);

void Uart_SendByte(uint8_t Byte);

void Uart_SendArry(uint8_t *Arry,uint16_t Length);
void Uart_SendString(char *String);
uint32_t Uart_Pow(uint32_t X, uint32_t Y);

void Uart_SendNumber(uint32_t Number, uint8_t Length);


void Uart_Printf(char *format, ...);

uint8_t Uart_GetRxFlag(void);

uint8_t Serial_GetRxData(void);

#endif
