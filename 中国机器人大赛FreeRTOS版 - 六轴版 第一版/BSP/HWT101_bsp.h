#ifndef __HWT101_BSP_H__
#define __HWT101_BSP_H__

#include "TaskWork.h"
#include "USART3.h"
#include "wit_c_sdk.h"
#include "USART.h"

extern float ANGLE;
void HWT101_Init(void);
int HWT101_work(void);

#endif
