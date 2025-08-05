#ifndef __USART4_H__
#define __USART4_H__
 
#include "TaskWork.h"
  
void UART4_Init(uint32_t __Baud);
void Serial_SendByte_USART4(uint8_t Byte);
void Serial_SendString_USART4(char *String);
void Serial_SendArray_USART4(uint8_t *Array, uint16_t Length);
uint32_t Serial_Pow_USART4(uint32_t X, uint32_t Y);
void Serial_SendNumber_USART4(uint32_t Number, uint8_t Length);
void Usart4WriteBuf(uint8_t *buf, uint8_t len);
void runActionGroup(uint8_t numOfAction, uint16_t Times);

#endif
