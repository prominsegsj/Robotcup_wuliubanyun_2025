#ifndef __USART5_H__
#define __USART5_H__

#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include "TaskWork.h"

/*FreeRtos文件内容*/
extern SemaphoreHandle_t BinarySem_OpenMv_Handle;
//树莓派视觉识别数据传送
struct PI_DATA {
    uint8_t QR_Result;
    uint16_t RingX;
    uint16_t RingY;
    uint8_t colorID;
    uint16_t colorX;
    uint16_t colorY;
};

void UART5_Init(uint32_t Bound);
void Serial_SendByte_UART5(uint8_t Byte);
void Serial_SendString_UART5(char *String);
void Serial_SendArray_UART5(uint8_t *Array, uint16_t Length);
uint32_t Serial_Pow_UART5(uint32_t X, uint32_t Y);
void Serial_SendNumber_UART5(uint32_t Number, uint8_t Length);

#endif
