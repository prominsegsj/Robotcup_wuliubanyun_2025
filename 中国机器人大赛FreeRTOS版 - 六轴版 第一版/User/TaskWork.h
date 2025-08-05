#ifndef __TASK_WORK_H__
#define __TASK_WORK_H__

/*头文件*/
#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Emm_V5.h"
#include "usart.h"
#include "Buzzer.h"
#include "OLED.h"
#include "board.h"
#include "LED.h"
#include "USART2.h"
#include "USART3.h"
#include "USART4.h"
#include "USART5.h"
#include "HWT101_BSP.h"

/*FreeRtos文件内容*/
extern SemaphoreHandle_t BinarySem_Motor_Handle;
extern SemaphoreHandle_t BinarySem_Pi_Handle;
extern SemaphoreHandle_t BinarySem_Servo_Handle;

/*外部声明全局变量*/
extern uint8_t M_Flag;
extern float ANGle;

/*宏定义*/
//任务顺序定义
#define Red   1
#define Green 2
#define Bule  3
#define Balck 4
#define Write 5
#define A 1
#define B 2
#define C 3
#define a 0
#define b 1
#define c 2
#define d 3
#define e 4

//车身运行指令
#define Front 1
#define Back  2
#define Left  3
#define Right 4
#define Turn_L  5
#define Turn_L1  6
#define Turn_L2  7
#define Turn_L3  8
#define Front_0  21
#define Left_0   22
#define Turn_L4  17
#define Turn_L5  18
#define Turn_R  9
#define Turn_R1  10
#define Turn_R2  11
#define DD1      12
#define DD2      23

#define Turn_R4  16
#define Turn_R5  19
#define Turn_R6  20

#define Turn_D1 3.461
#define Turn_D2 3.462

#define Put_S 0.505
#define Put_S1 3450
#define Put_S2 3460

#define Turn_R_Adjust 13
#define Turn_R_Adjust_1 14
#define Turn_L_Adjust_1 15
///载物转盘口位置定义
#define D_0 0
#define D_1 1
#define D_2 2
#define D_3 3
#define D_4 4
#define D_5 5
#define D_6 6
#define D_7 7
#define D_8 8
#define D_9 9
//电机控制的延时
#define V_150  175
#define A_150  175
#define D_TIM1 400   
#define D_TIM2 450   
#define D_TIM3 450 
//电机控制标志位
#define Car_Begin 10
#define Car_Stop  11
//树莓派指令
#define See_Ring  2
#define See_Color 1
#define See_Qr    3
#define See_Exit  4
#define Pi_Begin  10
#define Pi_Stop   11
#define Ring_Null     0
#define Ring_OK       1
#define Ring_TimeOut  2
#define Color_Null    0
#define Color_OK      1
#define Color_TimeOut 2
#define QR_Null       0
#define QR_OK         1
#define QR_TimeOut    2
//机械臂指令
#define Servo_Begin 10
#define Servo_Stop  11
//Task指令
#define Task_Ing    10
#define Task_Over   11
//次数指令
#define Task_1 1
#define Task_2 2
#define Task_3 3

/*函数定义*/
void Motor_Part(void *arg);
void Contral_Car(uint8_t Order,float Pos,uint32_t Angle,uint16_t V,uint8_t Acc,int D_TIM);
void Contral_Turn_Car(uint8_t Order,uint32_t T_angle);
void Pi_Part(void *arg);
void Contral_Pi(uint8_t Command);
void Servo_Part(void *arg);
void Contral_Servo(uint8_t Count);
void HWT101_Part(void *arg);

/*函数定义为主要任务服务函数*/
void Contral_Car_Turn_0(uint8_t Order,float T_anglE);
void Contral_Car_Turn_1(uint8_t Order,float T_anglE);
void Adjust_Car_END(int D_X,int D_Y);
void Wait_Car_Stop(void);
void Wait_Servo_Stop(void);
void Get_QR(void);
void Contral_Pan(uint8_t Num_Flag);
void Task2_Pan(uint8_t NUM);
void Task1_Pan(uint8_t NUM);
void Catch_Color_Order();
void Yaw_Zero(void);
void Catch_Material(void);

/*主要任务函数*/
void Main_Task_Part(void *arg);

#endif
