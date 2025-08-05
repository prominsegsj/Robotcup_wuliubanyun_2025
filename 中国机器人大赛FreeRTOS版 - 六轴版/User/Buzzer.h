#ifndef __BUZZER_H__
#define __BUZZER_H__

#include "sys.h" 

#define Beep(x) GPIO_WriteBit(GPIOA, GPIO_Pin_1, (BitAction)(x))
#define BeeP PAout(1)

void Beep_Init(void);
void Beep_ON(void);

#endif
