#ifndef __USART2_H__
#define __USART2_H__

#include "TaskWork.h"

#define RINGBUFF_LEN	(500)     //定义最大接收字节数 500
#define usize getRingBuffLenght()
#define code_c() initRingBuff()
#define udelete(x) deleteRingBuff(x)
#define u(x) read1BFromRingBuff(x)

void USART2_Init(uint32_t Bound);
void Serial_SendByte_USART2(uint8_t Byte);
void Serial_SendString_USART2(char *String);
void Serial_SendArray_USART2(uint8_t *Array, uint16_t Length);
uint32_t Serial_Pow_USART2(uint32_t X, uint32_t Y);
void Serial_SendNumber_USART2(uint32_t Number, uint8_t Length);
void Uart2Send(unsigned char *p_data, unsigned int uiSize);

/**
	打印到屏幕串口
*/
void TJCPrintf(const char *cmd, ...);
void initRingBuff(void);
void writeRingBuff(uint8_t data);
void deleteRingBuff(uint16_t size);
uint16_t getRingBuffLenght(void);
uint8_t read1BFromRingBuff(uint16_t position);
	
	
#endif
