#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "event_groups.h"
#include "queue.h"
/****************添加需要.h文件****************/
#include "TaskWork.h"

/****************任务函数声明******************/
static void BSP_Init(void);
static void AppTaskCreate(void *arg);
static void Text(void *arg);

/****************任务句柄创建*******************/
TaskHandle_t AppTaskCreateHandle;
TaskHandle_t Text_Handler;
TaskHandle_t Main_Task_PartHandler;
TaskHandle_t Motor_PartHandler;
TaskHandle_t Pi_PartHandler;
TaskHandle_t Servo_PartHandler;
TaskHandle_t HWT101_PartHandler;

/********************************** 内核对象句柄 *********************************/
/*
 * 信号量，消息队列，事件标志组，软件定时器这些都属于内核的对象，要想使用这些内核
 * 对象，必须先创建，创建成功之后会返回一个相应的句柄。实际上就是一个指针，后续我
 * 们就可以通过这个句柄操作这些内核对象。
 *
 * 内核对象说白了就是一种全局的数据结构，通过这些数据结构我们可以实现任务间的通信，
 * 任务间的事件同步等各种功能。至于这些功能的实现我们是通过调用这些内核对象的函数
 * 来完成的
 * 
 */
/****************事件句柄创建*******************/
EventGroupHandle_t xEventGroup;

/****************队列句柄创建*******************/
QueueHandle_t MotorQueue;  // 队列句柄 

//创建二值信号量句柄
SemaphoreHandle_t BinarySem_Motor_Handle =NULL;
SemaphoreHandle_t BinarySem_Pi_Handle =NULL;
SemaphoreHandle_t BinarySem_Servo_Handle =NULL;

int main(void)
{
	BaseType_t xReturn=pdPASS;
	
	//各个模块初始化
	BSP_Init();	
	
	// 初始化队列，长度为10，存储单个 MotorCmd_t 命令
	MotorQueue = xQueueCreate(10, sizeof(MotorCmd_t));
	
	//初始化事件
	xEventGroup = xEventGroupCreate();
	
	xReturn=xTaskCreate(	(TaskFunction_t )AppTaskCreate,  				/* 任务入口函数 */
                        (const char*    )"AppTaskCreate", 			/* 任务名字 */
                        (uint16_t       )512,  									/* 任务栈大小 */
                        (void*          )NULL,									/* 任务入口函数参数 */
                        (UBaseType_t    )1, 										/* 任务的优先级 */
                        (TaskHandle_t*  )&AppTaskCreateHandle); /* 任务句柄 */
	//检查队列和任务创建是否成功
	if((xReturn==pdPASS)&&(MotorQueue != NULL))
	{
		//初始化成功可以标志显示一下
		Beep_ON();
		vTaskStartScheduler();	//启动任务调度		
	}
	else
	{
		return -1;
	}
	while (1);
}

/***********各个外设模块初始化函数**********/
static void BSP_Init(void)
{
	LED_PWM_Init();      //补光灯初始化
	gray1_Init();				 //激光灰度初始化
	OLED_Init();				 //OLED显示屏初始化
	Beep_Init();				 //蜂鸣器初始化
	USART1_Init();       //步进电机控制通讯 波特率为115200
	USART2_Init(9600);   //串口屏
	initRingBuff();			 //串口屏必要初始化
	USART3_Init(115200); //HWT101陀螺仪通讯
	HWT101_Init();       //HWT101初始化配置	
	UART4_Init(9600);  	 //舵机控制板通讯  
	UART5_Init(9600);    //树莓派通讯
	LED_Init();					 //LED灯初始化
}

/***********创建任务函数********************/
static void AppTaskCreate(void *arg)
{
	BaseType_t xReturn=pdPASS;
	
	taskENTER_CRITICAL();//进入临界区
	
	/* 创建各个二值信号量*/
  BinarySem_Motor_Handle = xSemaphoreCreateBinary();
	BinarySem_Pi_Handle = xSemaphoreCreateBinary();
	BinarySem_Servo_Handle = xSemaphoreCreateBinary();
	
	if(BinarySem_Motor_Handle != NULL)
	{
		/* 创建后初始状态为不可用，需要先释放一次 */
		xSemaphoreGive(BinarySem_Motor_Handle);				
	}
	if(BinarySem_Pi_Handle != NULL)
	{
		/* 创建后初始状态为不可用，需要先释放一次 */
		xSemaphoreGive(BinarySem_Pi_Handle);				
	}	
	if(BinarySem_Servo_Handle != NULL)
	{
		/* 创建后初始状态为不可用，需要先释放一次 */
		xSemaphoreGive(BinarySem_Servo_Handle);				
	}	
	
	xReturn=xTaskCreate(	(TaskFunction_t )Text,  				/* 任务入口函数 */
                        (const char*    )"Text", 			  /* 任务名字 */
                        (uint16_t       )128,  					/* 任务栈大小 */
                        (void*          )NULL,					/* 任务入口函数参数 */
                        (UBaseType_t    )1, 						/* 任务的优先级 */
                        (TaskHandle_t*  )&Text_Handler); /* 任务句柄 */	

	xReturn=xTaskCreate(	(TaskFunction_t )HWT101_Part,  				/* 任务入口函数 */
                        (const char*    )"HWT101_Part", 			  /* 任务名字 */
                        (uint16_t       )128,  					/* 任务栈大小 */
                        (void*          )NULL,					/* 任务入口函数参数 */
                        (UBaseType_t    )1, 						/* 任务的优先级 */
                        (TaskHandle_t*  )&HWT101_PartHandler); /* 任务句柄 */	
												
	xReturn=xTaskCreate(	(TaskFunction_t )Main_Task_Part,  				/* 任务入口函数 */
                        (const char*    )"Main_Task_Part", 			/* 任务名字 */
                        (uint16_t       )1536,  									/* 任务栈大小 */
                        (void*          )NULL,									/* 任务入口函数参数 */
                        (UBaseType_t    )6, 										/* 任务的优先级 */
                        (TaskHandle_t*  )&Main_Task_PartHandler); /* 任务句柄 */	
												
												
	xReturn=xTaskCreate(	(TaskFunction_t )Motor_Part,  				  /* 任务入口函数 */
                        (const char*    )"Motor_Part", 			    /* 任务名字 */
                        (uint16_t       )512,  									/* 任务栈大小 */
                        (void*          )NULL,									/* 任务入口函数参数 */
                        (UBaseType_t    )5, 										/* 任务的优先级 */
                        (TaskHandle_t*  )&Motor_PartHandler);   /* 任务句柄 */
												
	xReturn=xTaskCreate(	(TaskFunction_t )Pi_Part,  				  /* 任务入口函数 */
                        (const char*    )"Pi_Part", 			    /* 任务名字 */
                        (uint16_t       )512,  									/* 任务栈大小 */
                        (void*          )NULL,									/* 任务入口函数参数 */
                        (UBaseType_t    )4, 										/* 任务的优先级 */
                        (TaskHandle_t*  )&Pi_PartHandler);  /* 任务句柄 */

	xReturn=xTaskCreate(	(TaskFunction_t )Servo_Part,  				  /* 任务入口函数 */
                        (const char*    )"Servo_Part", 			    /* 任务名字 */
                        (uint16_t       )512,  									/* 任务栈大小 */
                        (void*          )NULL,									/* 任务入口函数参数 */
                        (UBaseType_t    )3, 										/* 任务的优先级 */
                        (TaskHandle_t*  )&Servo_PartHandler);  /* 任务句柄 */

												
	vTaskDelete(AppTaskCreateHandle);//删除创建任务函数本身
												
	taskEXIT_CRITICAL();//退出临界区											
}



void Try(uint8_t Num)
{
	switch(Num)
	{
		//测试六轴转角
		case 1:
		{
			//速度模式
			Emm_V5_Vel_Control(1,1,60,60,1);
			vTaskDelay(10);
			Emm_V5_Vel_Control(2,1,60,60,1);
			vTaskDelay(10);
			Emm_V5_Vel_Control(3,1,60,60,1);
			vTaskDelay(10);
			Emm_V5_Vel_Control(4,1,60,60,1);
			vTaskDelay(10);
			Emm_V5_Synchronous_motion(0);
			
			vTaskDelay(50);
			Emm_V5_Stop_Now(1,1);
			vTaskDelay(10);
			Emm_V5_Stop_Now(2,1);
			vTaskDelay(10);
			Emm_V5_Stop_Now(3,1);
			vTaskDelay(10);
			Emm_V5_Stop_Now(4,1);				
			while(1)
			{
				//转角停止逻辑 90->86.58  100->96.58
				if(ANGle>=176.58)
				{			
//					vTaskDelay(10);	
					Emm_V5_Synchronous_motion(0);
					break;
				}	
				vTaskDelay(5);
			}

		}break;	
		//测试一路灰度
		case 2:
		{
			while(1)
			{
				OLED_ShowNum(4,1,GROY1,2);
				vTaskDelay(5);
			}
		}break;
		//测试led
		case 3:
		{
			vTaskDelay(3000);
			Set_LED(18);
		}break;
		//测试车身停止逻辑
		case 4:
		{
			Contral_Car(Front,5.00,0,150,150,D_TIM1);	
			Contral_Car(Front,3.00,0,150,150,D_TIM1);	
			Wait_Car_Stop();//等待车身停止信号	
			Beep_ON();
			Contral_Servo(1);
		}break;	
		//圆环识别
		case 5:
		{			
			Yaw_Zero();
			Contral_Servo(5);//机械臂伸出圆环识别

			vTaskDelay(1000);
			Adjust_Car();
			Contral_Car(Left,Put_S,0,120,120,D_TIM1); 
			Contral_Car(Right,Put_S,0,120,120,D_TIM1); 
			vTaskDelay(4000);
			
			//显示角度信息
			TJCPrintf("n5.val=%.f",ANGle*100);		
			
		}break;
		//测试底盘
		case 6:
		{
//			Contral_Car(Right,1.10,0,140,140,D_TIM1); 
			Contral_Turn_Car(DD1,20);
		}break;
		//测试转角函数
		case 7:
		{
			Contral_Car_Turn_0(Right,-180);
			
		}break;
		//测试机械臂
		case 8:
		{
			Contral_Servo(0);
			Contral_Car(Right,1.30,0,150,150,D_TIM1); 
			Contral_Car(Front,2.42,0,150,150,D_TIM1);
			
			Contral_Servo(1);			
		}break;
		case 9:
		{
			Catch_Material();//抓取物料
			Wait_Servo_Stop();
			Contral_Pan(D_2);
		}break;
	}
}


static void Text(void *arg)
{
	static uint8_t flag=0;
	while(1)
	{
		if(flag==0)
		{			
//			Contral_Servo(6);
//			Contral_Car_Turn_0(Right,-20);
////			Contral_Car_Turn_1(Right,90);		
//vTaskDelay(2800);		
//			TJCPrintf("n5.val=%.f",ANGle*100);			
			
//			Try(6);
//			Beep_ON();
			//测试使用		
			flag=1;
		}
		else
		{				
			vTaskDelay(10);
//			TJCPrintf("n5.val=%.f",ANGle*100);			
		}
	}
}

