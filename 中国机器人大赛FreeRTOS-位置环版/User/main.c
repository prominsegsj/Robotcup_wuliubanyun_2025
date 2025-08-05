#include "stm32f10x.h"                  // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
/****************添加需要.h文件****************/
#include "TaskWork.h"

/****************任务函数声明******************/
static void BSP_Init(void);
static void AppTaskCreate(void *arg);
static void Text(void *arg);


extern uint8_t Flag_Color;
extern uint8_t Flag_Ring;
extern uint8_t Flag_Exit;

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
 //创建二值信号量句柄
SemaphoreHandle_t BinarySem_Motor_Handle =NULL;
SemaphoreHandle_t BinarySem_Pi_Handle =NULL;
SemaphoreHandle_t BinarySem_Servo_Handle =NULL;

int main(void)
{
	BaseType_t xReturn=pdPASS;
	
	//各个模块初始化
	BSP_Init();	
	
	xReturn=xTaskCreate(	(TaskFunction_t )AppTaskCreate,  				/* 任务入口函数 */
                        (const char*    )"AppTaskCreate", 			/* 任务名字 */
                        (uint16_t       )512,  									/* 任务栈大小 */
                        (void*          )NULL,									/* 任务入口函数参数 */
                        (UBaseType_t    )1, 										/* 任务的优先级 */
                        (TaskHandle_t*  )&AppTaskCreateHandle); /* 任务句柄 */
	
	if(xReturn==pdPASS)
	{
		OLED_ShowString(1,1,"Init OK");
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
	USART1_Init();       //步进电机控制通讯
	USART2_Init(9600);   //二维码扫码通讯   
	USART3_Init(115200);   //HWT101陀螺仪通讯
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
//												
//	xReturn=xTaskCreate(	(TaskFunction_t )Main_Task_Part,  				/* 任务入口函数 */
//                        (const char*    )"Main_Task_Part", 			/* 任务名字 */
//                        (uint16_t       )1536,  									/* 任务栈大小 */
//                        (void*          )NULL,									/* 任务入口函数参数 */
//                        (UBaseType_t    )6, 										/* 任务的优先级 */
//                        (TaskHandle_t*  )&Main_Task_PartHandler); /* 任务句柄 */	
//												
												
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
			while(1)
			{
				//转角停止逻辑
				if(ANGle>=90)
				{
					Emm_V5_Stop_Now(1,1);
					vTaskDelay(10);
					Emm_V5_Stop_Now(2,1);
					vTaskDelay(10);
					Emm_V5_Stop_Now(3,1);
					vTaskDelay(10);
					Emm_V5_Stop_Now(4,1);
					vTaskDelay(10);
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
			while(1)
			{
				
				vTaskDelay(5);
			}
		}break;
		case 4:
		{
//			Contral_Car(Right,1.30,0,150,150,D_TIM1); 
			Contral_Car(Front,5.00,0,150,150,D_TIM1);	
			Contral_Car(Front,3.00,0,150,150,D_TIM1);	
			Wait_Car_Stop();//等待车身停止信号	

			
			Contral_Servo(1);
		}break;	
		case 5:
		{						
//			Contral_Servo(5);//机械臂伸出圆环识别

//			vTaskDelay(4000);
//			Set_LED(100);
//			Adjust_Car();
//			Set_LED(0);
			Contral_Car(Right,0.8,0,140,140,D_TIM1); 
			Contral_Car(Left,0.8,0,140,140,D_TIM1); 

		}break;
		case 6:
		{
			Contral_Car(Right,1.10,0,140,140,D_TIM1); 
		}break;
		case 7:
		{
			Beep_ON(); 
		}break;
		//测试六轴
		case 8:
		{
			OLED_ShowNum(4,1,ANGle,3);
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
			Try(5);
//			vTaskDelay(8000);
//			if (WitStartIYAWCali() != WIT_HAL_OK)      //只对Z轴置零起作用
//			{
//				OLED_ShowNum(2,1,121,3);
//			}
//			Beep_ON();
			//测试使用		
			flag=1;
		}
		else
		{	
//			OLED_ShowNum(4,1,ANGle,3);
			vTaskDelay(10);
		}
	}
}

