#ifndef __LED_H__
#define __LED_H__

#include "sys.h"

#define LED1_ON PBout(3)=1
#define LED1_OFF PBout(3)=0
#define LED2_ON PBout(4)=1
#define LED2_OFF PBout(4)=0
#define GROY1 PBin(9)

void LED_Init(void);
void LED_PWM_Init(void);
void gray1_Init(void);
void Set_LED(uint8_t PWM_Num);

#endif
