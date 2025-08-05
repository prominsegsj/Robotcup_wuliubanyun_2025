#ifndef __TASK_WORK_H__
#define __TASK_WORK_H__

/*头文件*/
#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "event_groups.h"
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

/*外部声明*/
/*FreeRtos文件内容*/
extern TaskHandle_t Main_Task_PartHandler;
extern TaskHandle_t Motor_PartHandler;
extern TaskHandle_t Pi_PartHandler;
extern TaskHandle_t Servo_PartHandler;
extern QueueHandle_t MotorQueue;
extern EventGroupHandle_t xEventGroup;
extern EventGroupHandle_t xEventGroup1;
extern EventGroupHandle_t xEventGroup2;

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
#define Front    1
#define Back     2
#define Left     3
#define Right    4
#define Turn_L   5
#define Turn_R   6
#define Front0   7
#define Back0    8
#define Left0    9
#define Right0   10
#define Turn_L1  1
#define Turn_L2  2
#define Turn_L3  3
#define Turn_L4  4
#define Turn_R0  5
#define Turn_R1  6
#define Turn_R2  7
#define DD1      8
#define DD2      9
#define Front_0  10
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
#define D_TIM1 450   
#define D_TIM2 450  
#define D_TIM3 350   

//树莓派指令
#define See_Ring  1
#define See_Color 2
#define See_Exit  3
#define See_Qr    4
#define Ring_Null     0
#define Ring_OK       1
#define Ring_TimeOut  2
#define Color_Null    0
#define Color_OK      1
#define Color_TimeOut 2
#define QR_Null       0
#define QR_OK         1
#define QR_TimeOut    2
//Task指令
#define Task_Ing    1
#define Task_Over   2
//等待相应的任务完成一次指令的最大时间
#define Motor_TIMEOUT_TICKS 8000
#define Servo_TIMEOUT_TICKS 7000
#define Pi_TIMEOUT_TICKS    7000
//事件标志位
#define BIT_MOTOR_DONE  (1 << 0)
#define BIT_SERVO_DONE  (1 << 1)
#define BIT_VISION_DONE (1 << 2)

//任务需求结构体
typedef struct {
    uint8_t order;
    float POS;
    uint32_t D_pos;
    uint16_t V;
    uint8_t Acc;
		uint8_t P_DIR[4];
    int d_TIM;
    uint8_t wait_flag;
} MotorCmd_t;

typedef struct {
    uint8_t result;
    uint16_t detail;
} TaskResult_t;

/*函数声明*/
/*主要任务函数*/
void Main_Task_Part(void *arg);
void Motor_Part(void *arg);
void Contral_Car(uint8_t order,float pos,uint32_t d_pos,uint16_t v,uint8_t acc,int d_TIM,uint8_t Wait_Flag);
void Pi_Part(void *arg);
void Contral_Pi(uint8_t Command,uint8_t Wait_Flag);
void Servo_Part(void *arg);
void Contral_Servo(uint8_t Count,uint8_t Wait_Flag);
void HWT101_Part(void *arg);
/*比赛任务服务函数*/
void Contral_Car_Turn_0(uint8_t Order_f,float T_anglE);
void Contral_Car_Turn_1(uint8_t Order_f,float T_anglE);
void Contral_Turn_Car(uint8_t Order,uint32_t D_POS);
void ADJUST_CAR1(void);
void ADJUST_CAR2(void);
void Adjust_Car(int D_X,int D_Y);
void Yaw_Zero(void);
void Catch_Material(void);
void Get_QR(void);
void Contral_Pan(uint8_t Num_Flag);
void Task2_Pan(uint8_t NUM);
void Task1_Pan(uint8_t NUM);
void Catch_Color_Order(void);
void Catch2_Color_Order(void);


#endif
