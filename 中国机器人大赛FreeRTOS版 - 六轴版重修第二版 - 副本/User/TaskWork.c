#include "TaskWork.h"   

//任务码顺序
uint8_t Order_5[16][5]={
	{Balck,Write,Red,Green,Bule},//1
	{Write,Balck,Red,Green,Bule},//2
	{Write,Balck,Green,Red,Bule},//3
	{Bule,Write,Balck,Red,Green},//4
	{Write,Red,Bule,Balck,Green},//5
	{Balck,Red,Bule,Write,Green},//6
	{Bule,Green,Balck,Write,Red},//7
	{Green,Write,Bule,Balck,Red},//8
	{Write,Green,Balck,Bule,Red},//9
	{Balck,Red,Bule,Green,Write},//10
	{Red,Bule,Green,Balck,Write},//11
	{Green,Red,Balck,Bule,Write},//12
	{Write,Red,Bule,Green,Balck},//13
	{Red,Green,Write,Bule,Balck},//14
	{Bule,Write,Green,Red,Balck},//15
	{Green,Bule,Red,Write,Balck} //16
};

uint8_t Order_3[6][3]={
	{A,B,C},//1
	{A,C,B},//2
	{B,A,C},//3
	{B,C,A},//4
	{C,A,B},//5
	{C,B,A} //6	
};

//视觉部分变量
uint8_t O_Flag=Pi_Stop;
//uint8_t Pi_Command=0;
uint8_t Flag_Color=10;
uint8_t Flag_Ring=10;
uint8_t Flag_Exit=10;
uint8_t Flag_QR=10;
uint8_t CMD_Circle[3]={0xFF,1,0XFE};
uint8_t CMD_Color[3]={0xFF,2,0XFE};
uint8_t CMD_Exit[3]={0xFF,3,0XFE};
uint8_t CMD_Qr[3]={0xFF,4,0XFE};
extern struct PI_DATA Pi_Data;
uint8_t True_Color_Order[5]={0,0,0,0,0};
uint8_t TRUE_I[5]={Red,Green,Bule,Balck,Write};
uint8_t Groy_Flag=0;
uint8_t NUM_Flag=0;
uint8_t TIME=0;
uint8_t QR_Num=0;
//二维码数据
extern int DATA1;
extern int DATA2;

//底盘控制标志位部分
uint8_t M_Flag=Car_Stop;
uint8_t motor_END_Flag=0;
int Delay_Tick=0;//控制车身运动的参数部分
uint8_t Order;
float Pos;
uint32_t D_pos;
int D_TIM; 
float Now_angle=0;
float now_angle=0;
extern float ANGle;
uint8_t Adjust_Flag=0;
//电机通讯控制
uint8_t cmd[3]={1,0x3A,0x6B}; 

//机械臂控制部分
uint8_t S_Flag=Servo_Stop;
uint8_t Servo_Count=0;
extern uint8_t SEROV_Flag;

//比赛任务流程标志位
uint8_t Main_Flag=Task_Ing;

/*********************************以上部分为该文件内使用到的全局变量定义**************************************************************************************/
extern TaskHandle_t Main_Task_PartHandler;
extern TaskHandle_t Motor_PartHandler;
extern TaskHandle_t Pi_PartHandler;
extern TaskHandle_t Servo_PartHandler;

extern QueueHandle_t MotorQueue;


/****************比赛任务反馈结构体*******************/
typedef struct {
    uint8_t result;
    uint16_t detail;
} TaskResult_t;

TaskResult_t Motor_Result;
TaskResult_t Pi_Result;
TaskResult_t Servo_Result;

void Main_Task_Part(void *arg)
{
	while(1)
	{
		if(Main_Flag==Task_Ing)
		{
			//事件清除
			xEventGroupClearBits(xEventGroup, BIT_MOTOR_DONE | BIT_SERVO_DONE | BIT_VISION_DONE);
			
			
			Contral_Car(Right,1.30,0,150,150,D_TIM1,1); 
			Contral_Car(Front,2.60,0,150,150,D_TIM1,0);
			
			/*****最后完成任务跳出循环*****/
			Main_Flag=Task_Over;
		}		
		else if(Main_Flag==Task_Over)
		{
			
			vTaskDelay(10);
		}
		
	}
}

//电机部分
void Motor_Part(void *arg)
{
	MotorCmd_t MOTOR;
	while(1)
	{
		if (xQueueReceive(MotorQueue, &MOTOR, portMAX_DELAY) == pdPASS)
		{
			//赋值方向
			switch(MOTOR.order)
			{
				case Front:{MOTOR.P_DIR[0]=1;MOTOR.P_DIR[1]=1;MOTOR.P_DIR[2]=0;MOTOR.P_DIR[3]=0;MOTOR.POS=3200*Pos;}break;//前进
				case Back:{MOTOR.P_DIR[0]=0;MOTOR.P_DIR[1]=0;MOTOR.P_DIR[2]=1;MOTOR.P_DIR[3]=1;MOTOR.POS=3200*Pos;}break; //后退
				case Left:{MOTOR.P_DIR[0]=0;MOTOR.P_DIR[1]=1;MOTOR.P_DIR[2]=0;MOTOR.P_DIR[3]=1;MOTOR.POS=3200*Pos;}break; //左平移
				case Right:{MOTOR.P_DIR[0]=1;MOTOR.P_DIR[1]=0;MOTOR.P_DIR[2]=1;MOTOR.P_DIR[3]=0;MOTOR.POS=3200*Pos;}break;//右平移
					
				case Turn_L:{MOTOR.P_DIR[0]=0;MOTOR.P_DIR[1]=0;MOTOR.P_DIR[2]=0;MOTOR.P_DIR[3]=0;MOTOR.V=300;MOTOR.Acc=130;MOTOR.POS=MOTOR.D_pos;}break;//向左原地转向
				case Turn_R:{MOTOR.P_DIR[0]=1;MOTOR.P_DIR[1]=1;MOTOR.P_DIR[2]=1;MOTOR.P_DIR[3]=1;MOTOR.V=300;MOTOR.Acc=130;MOTOR.POS=MOTOR.D_pos;}break;//向右原地转向	
									
				case Front_0:{MOTOR.P_DIR[0]=1;MOTOR.P_DIR[1]=1;MOTOR.P_DIR[2]=0;MOTOR.P_DIR[3]=0;MOTOR.POS=MOTOR.D_pos;}break;//前进具体的脉冲数，为了精细控制行进距离
				case Back_0:{MOTOR.P_DIR[0]=0;MOTOR.P_DIR[1]=0;MOTOR.P_DIR[2]=1;MOTOR.P_DIR[3]=1;MOTOR.POS=MOTOR.D_pos;}break; //后退具体的脉冲数，为了精细控制行进距离
				case Left_0:{MOTOR.P_DIR[0]=0;MOTOR.P_DIR[1]=1;MOTOR.P_DIR[2]=0;MOTOR.P_DIR[3]=1;MOTOR.POS=MOTOR.D_pos;}break; //左平移具体的脉冲数，为了精细控制行进距离 
				case Right_0:{MOTOR.P_DIR[0]=1;MOTOR.P_DIR[1]=0;MOTOR.P_DIR[2]=1;MOTOR.P_DIR[3]=0;MOTOR.POS=MOTOR.D_pos;}break;//右平移具体的脉冲数，为了精细控制行进距离
			}
			//发送控制指令
			Emm_V5_Pos_Control(1, MOTOR.P_DIR[0], MOTOR.V, MOTOR.Acc, MOTOR.POS, 0, 1);
			vTaskDelay(10);
			Emm_V5_Pos_Control(2, MOTOR.P_DIR[1], MOTOR.V, MOTOR.Acc, MOTOR.POS, 0, 1);
			vTaskDelay(10);
			Emm_V5_Pos_Control(3, MOTOR.P_DIR[2], MOTOR.V, MOTOR.Acc, MOTOR.POS, 0, 1);
			vTaskDelay(10);
			Emm_V5_Pos_Control(4, MOTOR.P_DIR[3], MOTOR.V, MOTOR.Acc, MOTOR.POS, 0, 1);
			vTaskDelay(10);					
			Emm_V5_Synchronous_motion(0);
			
			motor_END_Flag=1;		
			
			usart_SendCmd(cmd, 3);
			
			//等待电机控制返回信息
			while(motor_END_Flag)
			{
				usart_SendCmd(cmd, 3);
				vTaskDelay(25);
				//通过串口1发送判断电机是否到位，到位电机则通过串口1返回通知
				if((rxCmd[2]&0x02)==0x02)
				{				
					vTaskDelay(MOTOR.d_TIM);//给定车身停止缓冲延时
					Motor_Result.result=1;  //需要返回值来表示是否执行成功 0 1
					Delay_Tick=0;           //延时时间清零
					motor_END_Flag=0;       //退出标志位	
					break;
				}
				else
				{
					Delay_Tick++;					
					//防止小车卡死，大于7秒后直接退出 有两个跳出超时机制，在外部主函数中还有事件超时等待为Motor_TIMEOUT_TICKS
					if(Delay_Tick>250)
					{
						Motor_Result.result=0;//需要返回值来表示是否执行成功 0 1
						Delay_Tick=0;         //延时时间清零
						motor_END_Flag=0;	    //退出标志位	
						break;
					}	
				}
			}			
			// 事件通知控制任务
			xEventGroupSetBits(xEventGroup, BIT_MOTOR_DONE);
		}
		else
		{
			vTaskDelay(10);
		}			
	}	
}

//任务流程函数和小车底盘控制桥梁函数
void Contral_Car(uint8_t order,float pos,uint32_t d_pos,uint16_t v,uint8_t acc,int d_TIM,uint8_t Wait_Flag)
{
	//全局变量的更改和参数数据传递	
	MotorCmd_t MYCmd= 
	{
		.order=order,		//底盘运动方向位
		.POS=pos, 			//位移距离
		.D_pos=d_pos,		//具体的脉冲
		.V=v,						//电机速度
		.Acc=acc,				//电机加速度
		.d_TIM=d_TIM,		//车身停止缓冲时间
		.wait_flag=Wait_Flag
	};		
	//事件清除
	xEventGroupClearBits(xEventGroup, BIT_MOTOR_DONE);	
	// 发送到队列
	if(xQueueSend(MotorQueue,&MYCmd,pdMS_TO_TICKS(100))==pdTRUE)
	{
		// 启动电机任务
		Motor_Result.result=0xFF;	
		if(MYCmd.wait_flag)
		{
			//等待电机返回状态返回
			EventBits_t bits = xEventGroupWaitBits(xEventGroup, BIT_MOTOR_DONE, pdTRUE, pdTRUE, Motor_TIMEOUT_TICKS);
			//如果电机超时未完成动作则执行下面逻辑将标志数据置值
			if ((bits & BIT_MOTOR_DONE) == 0) 
			{
				Motor_Result.result = 0;   //表示超时
				Motor_Result.detail = Motor_TIMEOUT_TICKS;//超时时间
			}			
		}
		else if(MYCmd.wait_flag==0)
		{
			//如果不需要等待直接运行下一个任务就好了
			
		}			
	}
}

//树莓派视觉部分
void Pi_Part(void *arg)
{
	uint32_t Pi_Command;//要进行识别的控制指令
	while(1)
	{		
		if (xTaskNotifyWait(0,0,&Pi_Command,portMAX_DELAY) == pdPASS)//等待释放信号
		{			
			uint8_t CMD_Pi[3]={0xFF,Pi_Command,0XFE};
			Serial_SendArray_UART5(CMD_Pi,3);			
		}
		else
		{
			vTaskDelay(10);			
		}				
	}
}

//任务流程函数和树莓派控制桥梁函数
void Contral_Pi(uint8_t Command,uint8_t Wait_Flag)
{
	//将对应的标志位清零
	Flag_Color=Color_Null;
	Flag_Ring=Ring_Null;
	Flag_QR=QR_Null;
	//事件清除
	xEventGroupClearBits(xEventGroup, BIT_VISION_DONE);
	// 启动树莓派任务
	Pi_Result.result=0xFF;	//清楚标志位
	xTaskNotify(Pi_PartHandler, Command, eSetValueWithOverwrite);//eSetValueWithOverwrite强制覆盖目标任务当前的通知值为：Command
	//判断是否需要等待树莓派完成动作1为需要等待，0为不需要等待
	if(Wait_Flag==1)
	{
		//等待与树莓派通讯的串口返回状态
		EventBits_t bits = xEventGroupWaitBits(xEventGroup, BIT_VISION_DONE, pdTRUE, pdTRUE, Pi_TIMEOUT_TICKS);
		//如果树莓派超时未完成动作则执行下面逻辑将标志数据置值
		if ((bits & BIT_VISION_DONE) == 0) 
		{
			Pi_Result.result = 0;   //表示超时
			Pi_Result.detail = 7000;
		}
		else
		{
			Pi_Result.result=1;//表示成功接收到视觉反馈
		}			
	}
	else if(Wait_Flag==0)
	{
		//如果不需要等待直接运行下一个任务就好了
		
	}	
}

//机械臂部分
void Servo_Part(void *arg)
{
	uint32_t Servo_Count;//要执行的动作组
	while(1)
	{		
		if (xTaskNotifyWait(0,0,&Servo_Count,portMAX_DELAY) == pdPASS)//等待释放信号
		{						
			runActionGroup(Servo_Count,1);
		}
		else
		{
			vTaskDelay(10);			
		}	
	}
}

//任务流程函数和机械臂控制桥梁函数
void Contral_Servo(uint8_t Count,uint8_t Wait_Flag)
{	
	//事件清除
	xEventGroupClearBits(xEventGroup, BIT_SERVO_DONE);
	// 启动舵机任务
	Servo_Result.result=0xFF;	//清楚标志位
	xTaskNotify(Servo_PartHandler, Count, eSetValueWithOverwrite);//eSetValueWithOverwrite强制覆盖目标任务当前的通知值为：Count
	//判断是否需要等待舵机完成动作1为需要等待，0为不需要等待
	if(Wait_Flag==1)
	{
		//等待与舵机通讯的串口返回状态
		EventBits_t bits = xEventGroupWaitBits(xEventGroup, BIT_SERVO_DONE, pdTRUE, pdTRUE, Servo_TIMEOUT_TICKS);
		//如果舵机超时未完成动作则执行下面逻辑将标志数据置值
		if ((bits & BIT_SERVO_DONE) == 0) 
		{
			Servo_Result.result = 0;   //表示超时
			Servo_Result.detail = 7000;
		}
		else
		{
			Servo_Result.result=1;//表示成功接收到舵机反馈
		}			
	}
	else if(Wait_Flag==0)
	{
		//如果不需要等待直接运行下一个任务就好了
		
	}		
}

//HWT101六轴获取信息部分
void HWT101_Part(void *arg)
{
	while(1)
	{
		HWT101_work();
		vTaskDelay(10);
	}
}

/*********************************以上部分为各个模块的封装控制部分，下面部分为主要的任务控制函数*******************************************************************/
//通过六轴的值控制小车转向到指定位置
void Contral_Car_Turn_0(uint8_t Order_f,float T_anglE)
{	
	uint8_t F=3;
	
	if (WitStartIYAWCali() != WIT_HAL_OK)      //只对Z轴置零起作用
	{
		//如果置零不成功则：
		Beep_ON();
	}	
	//延时缓冲
	vTaskDelay(100);
	if(Order_f==Left)
	{
		F=1;
	}
	else if(Order_f==Right)
	{
		F=0;
	}
	//速度模式
	Emm_V5_Vel_Control(1,F,60,60,1);
	vTaskDelay(10);
	Emm_V5_Vel_Control(2,F,60,60,1);
	vTaskDelay(10);
	Emm_V5_Vel_Control(3,F,60,60,1);
	vTaskDelay(10);
	Emm_V5_Vel_Control(4,F,60,60,1);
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

	if(T_anglE>0)
	{		
		while(1)
		{			
			//转角停止逻辑
			if(ANGle>=T_anglE-3.56)
			{
				Emm_V5_Synchronous_motion(0);
				break;
			}	
			vTaskDelay(5);
		}		
	}
	else if(T_anglE<0)
	{	
		while(1)
		{			
			//转角停止逻辑
			if(ANGle<=T_anglE+3.582)
			{
				Emm_V5_Synchronous_motion(0);
				break;
			}	
			vTaskDelay(5);
		}	
	}
	//显示角度信息
	TJCPrintf("n5.val=%.f",ANGle*100);			
}

void Contral_Car_Turn_1(uint8_t Order_f,float T_anglE)
{	
	uint8_t F=3;
	float Now_Angle=ANGle;
	if(Order_f==Left)
	{
		F=1;
	}
	else if(Order_f==Right)
	{
		F=0;
	}
	//速度模式
	Emm_V5_Vel_Control(1,F,60,60,1);
	vTaskDelay(10);
	Emm_V5_Vel_Control(2,F,60,60,1);
	vTaskDelay(10);
	Emm_V5_Vel_Control(3,F,60,60,1);
	vTaskDelay(10);
	Emm_V5_Vel_Control(4,F,60,60,1);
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

	if(T_anglE>0)
	{		
		while(1)
		{
			if(Now_Angle>T_anglE)
			{
				//转角停止逻辑
				if(T_anglE+Turn_D2>=ANGle)
				{
					Emm_V5_Synchronous_motion(0);
					break;
				}					
			}
			else if(Now_Angle<T_anglE)
			{
				//转角停止逻辑
				if(ANGle>=T_anglE-Turn_D2)
				{
					Emm_V5_Synchronous_motion(0);
					break;
				}					
			}
			vTaskDelay(3);
		}		
	}
	else if(T_anglE<0)
	{	
		while(1)
		{			
			//转角停止逻辑
			if(ANGle>=T_anglE+3.20)
			{
				Emm_V5_Synchronous_motion(0);
				break;
			}	
			vTaskDelay(5);
		}	
	}
	//显示角度信息
	TJCPrintf("n5.val=%.f",ANGle*100);		
}

//控制小车转向
void Contral_Turn_Car(uint8_t Order,uint32_t T_angle)
{
	switch(Order)
	{
		case Turn_L:Contral_Car(Turn_L,0,3730,0,0,D_TIM1);break;
		case Turn_L1:Contral_Car(Turn_L,0,1700,0,0,D_TIM1);break;
		case Turn_L2:Contral_Car(Turn_L,0,1340,0,0,D_TIM1);break;
		case Turn_L3:Contral_Car(Turn_L,0,1320,0,0,D_TIM1);break;
		
		case Turn_L4:Contral_Car(Turn_L,0,1240,0,0,D_TIM1);break;
		case Turn_L5:Contral_Car(Turn_L,0,1690,0,0,D_TIM1);break;		
		
		case Turn_R:Contral_Car(Turn_R,0,2400,0,0,D_TIM1);break;
		case Turn_R1:Contral_Car(Turn_R,0,1100,0,0,D_TIM1);break;
		case Turn_R2:Contral_Car(Turn_R,0,900,0,0,D_TIM1);break;
		
		case Turn_R4:Contral_Car(Turn_R,0,3730,0,0,D_TIM1);break;
		case Turn_R5:Contral_Car(Turn_R,0,3800,0,0,D_TIM1);break;
		case Turn_R6:Contral_Car(Turn_R,0,3800,0,0,D_TIM1);break;	
		
		case Turn_R_Adjust:Contral_Car(Turn_R,0,80,0,0,D_TIM1);break;	
		case Turn_R_Adjust_1:Contral_Car(Turn_R,0,80,0,0,D_TIM1);break;	
		case Turn_L_Adjust_1:Contral_Car(Turn_L,0,80,0,0,D_TIM1);break;		
		
		case DD1:Contral_Car(Turn_L,0,T_angle,0,0,D_TIM1);break;
		
		case DD2:Contral_Car(Turn_R,0,T_angle,0,0,D_TIM1);break;		
		
		case Front_0:Contral_Car(Front_0,0,T_angle,140,140,D_TIM1);break;
		
	}
	//显示角度信息
	TJCPrintf("n5.val=%.f",ANGle*100);		

}

//微调根据车身回正
void ADJUST_CAR(void)
{
	uint32_t AD=0;
	if(ANGle>-179.85&&ANGle<0)
	{
		AD=(ANGle+180)*50;
		Contral_Turn_Car(DD1,AD);
		Adjust_Flag=1;
	}	
}

//微调根据车身回正任务二
void ADJUST_CAR1(void)
{
	uint32_t AD=0;
	if(ANGle>-89.85&&ANGle<0)
	{
		AD=(ANGle+90)*50;
		Contral_Turn_Car(DD1,AD);
	}		
	else if(ANGle<-90.15&&ANGle<0)
	{
		AD=(ANGle+91)*50;
		Contral_Turn_Car(DD1,AD);		
	}
}

void Adjust_Car(void)
{
	//防止误判识别到正确的圆环而立刻退出
	static uint8_t ABC_Flag=0;
	//标记未识别到圆环的次数
	uint8_t UN=0;
	//电机位置一次函数的b值
	float B_x=1.211;
	float B_y=0.714;
	//最终的电机位置一次函数输出值
	float Temp_x=0;
	float Temp_y=0;
	//控制是否调整完车身的标志
	uint8_t Flag=1;
	//圆环识别的X,Y坐标储存
	uint16_t x=0;
	uint16_t y=0;
	//圆环安全范围的X，Y的最大值和最小值（一定要给一个安全范围，不要一个特定的数值，不然车身回卡住）
	//视觉判断圆环最佳位置:407 237 (可按实际情况来修改)
	uint16_t x_min=405;
	uint16_t x_max=409;
	uint16_t y_min=235;
	uint16_t y_max=239;
	Set_LED(90);
	while (Flag)
	{
		/***********等待Y轴方向完全停止完成*************/
		while(M_Flag==Car_Begin)
		{
			vTaskDelay(1);
		}
		Contral_Pi(See_Ring);
		/***********等待树莓派识别完成*************/
		while(O_Flag==Pi_Begin)
		{
			vTaskDelay(1);
		}	
		x=Pi_Data.RingX;
		y=Pi_Data.RingY;
		/***********处理未识别到圆环的情况*************/
		if(Flag_Ring==Ring_TimeOut)
		{
			Beep_ON();
			UN++;
			if(UN>=2)
			{
				Flag=0;
				UN=0;
				break;
			}
			//未识别到圆环车身执行的动作（按实际情况来调整）
			Contral_Car(Front,0.1,0,200,100,D_TIM1);
			Contral_Car(Left,0.09,0,200,100,D_TIM1);
			continue;	
		}		
		/***********判断已经调整好的范围区间*************/
		if((x<=x_max&&x>=x_min)&&(y<=y_max&&y>=y_min))
		{
			ABC_Flag+=1;
			if(ABC_Flag==2)
			{
				Flag=0;
				ABC_Flag=0;
				break;				
			}							
		}
		else
		{
			/***********先调整X轴的位置*************/
			Temp_x=0.814-0.002*x;
			if(Temp_x>0)
			{
				Contral_Car(Front,Temp_x,0,40,40,D_TIM2);
			}
			else if(Temp_x<0)
			{
				Temp_x=-Temp_x;
				Contral_Car(Back,Temp_x,0,40,40,D_TIM2);
			}
			/***********再调整y轴的位置*************/	
			Temp_y=0.474-0.002*y;
			if(Temp_y>0)
			{
				Contral_Car(Left,Temp_y,0,40,40,D_TIM2);
			}
			else if(Temp_y<0)
			{
				Temp_y=-Temp_y;
				Contral_Car(Right,Temp_y,0,40,40,D_TIM2);
			}
			vTaskDelay(200);
		}		
	}
	Set_LED(0);
	TJCPrintf("n3.val=%d",Pi_Data.RingX);
	TJCPrintf("n4.val=%d",Pi_Data.RingY);		

}

void Adjust_Car_1(void)
{
	//防止误判识别到正确的圆环而立刻退出
	static uint8_t ABC_Flag=0;
	//标记未识别到圆环的次数
	uint8_t UN=0;
	//电机位置一次函数的b值
	float B_x=1.211;
	float B_y=0.714;
	//最终的电机位置一次函数输出值
	float Temp_x=0;
	float Temp_y=0;
	//控制是否调整完车身的标志
	uint8_t Flag=1;
	//圆环识别的X,Y坐标储存
	uint16_t x=0;
	uint16_t y=0;
	//圆环安全范围的X，Y的最大值和最小值（一定要给一个安全范围，不要一个特定的数值，不然车身回卡住）
	//视觉判断圆环最佳位置:410 235 (可按实际情况来修改)
	uint16_t x_min=408;
	uint16_t x_max=412;
	uint16_t y_min=233;
	uint16_t y_max=237;
	Set_LED(90);
	while (Flag)
	{
		/***********等待Y轴方向完全停止完成*************/
		while(M_Flag==Car_Begin)
		{
			vTaskDelay(1);
		}
		Contral_Pi(See_Ring);
		/***********等待树莓派识别完成*************/
		while(O_Flag==Pi_Begin)
		{
			vTaskDelay(1);
		}	
		x=Pi_Data.RingX;
		y=Pi_Data.RingY;
		/***********处理未识别到圆环的情况*************/
		if(Flag_Ring==Ring_TimeOut)
		{
			Beep_ON();
			UN++;
			if(UN>=2)
			{
				Flag=0;
				UN=0;
				break;
			}
			//未识别到圆环车身执行的动作（按实际情况来调整）
			Contral_Car(Front,0.1,0,200,100,D_TIM1);
			Contral_Car(Left,0.09,0,200,100,D_TIM1);
			continue;	
		}		
		/***********判断已经调整好的范围区间*************/
		if((x<=x_max&&x>=x_min)&&(y<=y_max&&y>=y_min))
		{
			ABC_Flag+=1;
			if(ABC_Flag==2)
			{
				Flag=0;
				ABC_Flag=0;
				break;				
			}							
		}
		else
		{
			/***********先调整X轴的位置*************/
			Temp_x=0.82-0.002*x;
			if(Temp_x>0)
			{
				Contral_Car(Front,Temp_x,0,40,40,D_TIM2);
			}
			else if(Temp_x<0)
			{
				Temp_x=-Temp_x;
				Contral_Car(Back,Temp_x,0,40,40,D_TIM2);
			}
			/***********再调整y轴的位置*************/	
			Temp_y=0.47-0.002*y;
			if(Temp_y>0)
			{
				Contral_Car(Left,Temp_y,0,40,40,D_TIM2);
			}
			else if(Temp_y<0)
			{
				Temp_y=-Temp_y;
				Contral_Car(Right,Temp_y,0,40,40,D_TIM2);
			}
			vTaskDelay(200);
		}		
	}
	Set_LED(0);
	TJCPrintf("n3.val=%d",Pi_Data.RingX);
	TJCPrintf("n4.val=%d",Pi_Data.RingY);		
}

void Adjust_Car_2(void)
{
	//防止误判识别到正确的圆环而立刻退出
	static uint8_t ABC_Flag=0;
	//标记未识别到圆环的次数
	uint8_t UN=0;
	//电机位置一次函数的b值
	float B_x=1.211;
	float B_y=0.714;
	//最终的电机位置一次函数输出值
	float Temp_x=0;
	float Temp_y=0;
	//控制是否调整完车身的标志
	uint8_t Flag=1;
	//圆环识别的X,Y坐标储存
	uint16_t x=0;
	uint16_t y=0;
	//圆环安全范围的X，Y的最大值和最小值（一定要给一个安全范围，不要一个特定的数值，不然车身回卡住）
	//视觉判断圆环最佳位置:412 231 (可按实际情况来修改)
	uint16_t x_min=410;
	uint16_t x_max=414;
	uint16_t y_min=229;
	uint16_t y_max=233;
	Set_LED(90);
	while (Flag)
	{
		/***********等待Y轴方向完全停止完成*************/
		while(M_Flag==Car_Begin)
		{
			vTaskDelay(1);
		}
		Contral_Pi(See_Ring);
		/***********等待树莓派识别完成*************/
		while(O_Flag==Pi_Begin)
		{
			vTaskDelay(1);
		}	
		x=Pi_Data.RingX;
		y=Pi_Data.RingY;
		/***********处理未识别到圆环的情况*************/
		if(Flag_Ring==Ring_TimeOut)
		{
			Beep_ON();
			UN++;
			if(UN>=2)
			{
				Flag=0;
				UN=0;
				break;
			}
			//未识别到圆环车身执行的动作（按实际情况来调整）
			Contral_Car(Front,0.1,0,200,100,D_TIM1);
			Contral_Car(Left,0.09,0,200,100,D_TIM1);
			continue;	
		}		
		/***********判断已经调整好的范围区间*************/
		if((x<=x_max&&x>=x_min)&&(y<=y_max&&y>=y_min))
		{
			ABC_Flag+=1;
			if(ABC_Flag==2)
			{
				Flag=0;
				ABC_Flag=0;
				break;				
			}							
		}
		else
		{
			/***********先调整X轴的位置*************/
			Temp_x=0.824-0.002*x;
			if(Temp_x>0)
			{
				Contral_Car(Front,Temp_x,0,40,40,D_TIM2);
			}
			else if(Temp_x<0)
			{
				Temp_x=-Temp_x;
				Contral_Car(Back,Temp_x,0,40,40,D_TIM2);
			}
			/***********再调整y轴的位置*************/	
			Temp_y=0.462-0.002*y;
			if(Temp_y>0)
			{
				Contral_Car(Left,Temp_y,0,40,40,D_TIM2);
			}
			else if(Temp_y<0)
			{
				Temp_y=-Temp_y;
				Contral_Car(Right,Temp_y,0,40,40,D_TIM2);
			}
			vTaskDelay(200);
		}		
	}
	Set_LED(0);
	TJCPrintf("n3.val=%d",Pi_Data.RingX);
	TJCPrintf("n4.val=%d",Pi_Data.RingY);		
}

/***********等待底盘运动停止*************/
void Wait_Car_Stop(void)
{
	uint8_t STOP_Flag=1;
	uint8_t NUM_FLAG=0;
	//等待底盘控制完释放信号量
	while(xSemaphoreTake(BinarySem_Motor_Handle, portMAX_DELAY) != pdTRUE)
	{
		vTaskDelay(10);
	}
	vTaskDelay(300);
//	while(xSemaphoreTake(BinarySem_Motor_Handle, portMAX_DELAY) != pdTRUE)
//	{
//		vTaskDelay(10);
//	}	
}

/***********等待机械臂运动停止*************/
void Wait_Servo_Stop(void)
{
	//等待机械臂停下
	while(S_Flag==Servo_Begin)
	{
		vTaskDelay(1);
	}
}

/***********等待机械臂运动停止*************/
void Yaw_Zero(void)
{
	if (WitStartIYAWCali() != WIT_HAL_OK)      //只对Z轴置零起作用
	{
		Beep_ON();
	}		
			TJCPrintf("n5.val=%.f",ANGle*100);		
}

/***********抓取物料到载盘内*************/
void Catch_Material(void)
{
	Contral_Servo(3);
	Contral_Servo(4);	
}

/***********获取二维码*************/
void Get_QR(void)
{
	Contral_Pi(See_Qr);	
	while(Flag_QR!=QR_OK)
	{
		if(Flag_QR==QR_TimeOut)
		{
			Contral_Car(Right,0.10,0,150,150,D_TIM1);
			Contral_Pi(See_Qr);	
		}
		vTaskDelay(1);
	}
	QR_Num=Pi_Data.QR_Result;
}

//载物盘的旋转盘口封装 
void Contral_Pan(uint8_t Num_Flag)
{
	//随时记录当前位置
	static uint8_t Now_Flag=0;
	int D_Num=0;
	//计算目标位置和当前位置的差值
	D_Num=Num_Flag-Now_Flag;	
	if(D_Num>=0)
	{
		if(D_Num<=5)
		{
			Emm_V5_Pos_Control(5,1,50,50,320*D_Num,0,0);//调整转盘正对口
		}
		else if(D_Num>5)
		{
			D_Num=D_Num-2*(D_Num%5);
			Emm_V5_Pos_Control(5,0,50,50,320*D_Num,0,0);//调整转盘正对口
		}		
	}	
	else if(D_Num<0)
	{
		D_Num=-D_Num;
		if(D_Num<=5)
		{
			Emm_V5_Pos_Control(5,0,50,50,320*D_Num,0,0);//调整转盘正对口
		}
		else if(D_Num>5)
		{
			D_Num=D_Num-2*(D_Num%5);
			Emm_V5_Pos_Control(5,1,50,50,320*D_Num,0,0);//调整转盘正对口
		}
	}	
	Now_Flag=Num_Flag;//更新当前位置
}

/*
ABC物料在取走的时候顺序是按扫码得到的顺序存好的 0 2 4
此函数传入的参数为需要转口转出的物料为哪一个：A或B或C
*/	
void Task2_Pan(uint8_t NUM)
{
	/*
	在冠亚季处需要放三次，顺序是先放亚B，再冠A，再季C
	*/
	int ID=0;
	
	for(;ID<3;ID++)
	{
		//轮巡查找需要的转盘口在哪一位ID
		if(Order_3[Pi_Data.QR_Result-1][ID]==NUM)
		{
			break;
		}
	}
	Contral_Pan(2*ID);	
}

/*
五个颜色物料在取走的时候顺序是按扫码得到的顺序存好的 0 2 4 6 8
此函数传入的参数为需要转口转出的物料为哪一个：
Order_5[Pi_Data.QR_Result-1][a]或
Order_5[Pi_Data.QR_Result-1][b]或
Order_5[Pi_Data.QR_Result-1][c]或
Order_5[Pi_Data.QR_Result-1][d]或
Order_5[Pi_Data.QR_Result-1][e]
Balck或Write或Red或Green或Bule
*/	
void Task1_Pan(uint8_t NUM)
{
	/*
	存放五个物料的顺序是a,b,c,d,e,f
	*/
	int ID=0;	
	for(;ID<5;ID++)
	{
		//轮巡查找需要的转盘口在哪一位ID
		if(True_Color_Order[ID]==NUM)
		{
			break;
		}
	}
	Contral_Pan(2*ID);	
}

/*
在五个物料处分别按顺序序号获取物料颜色
*/
void Catch_Color_Order(void)
{
	Set_LED(5);
	NUM_Flag+=1;
//	Wait_Car_Stop();//等待车身停止
	Contral_Pi(See_Color);	
	//等待识别反馈
	while((Flag_Color!=Color_TimeOut)&&(Flag_Color!=Color_OK))
	{
		vTaskDelay(5);
	}
	if(Flag_Color==Color_OK)
	{
		TRUE_I[Pi_Data.colorID-1]=0;
		TIME++;
		True_Color_Order[NUM_Flag-1]=Pi_Data.colorID;//将识别到的颜色按顺序序号存储在实际数组中	
	}
	else if(Flag_Color==Color_TimeOut)
	{
		Beep_ON();			
		//此处可加一路激光灰度来测黑白逻辑
		Groy_Flag=1;	
	}
	Set_LED(0);	
	
}

void Catch2_Color_Order(void)
{
	if(Groy_Flag==1)
	{
		vTaskDelay(700);
		if(GROY1==0)
		{
			Pi_Data.colorID=Write;

		}	
		else if(GROY1==1)
		{
			Pi_Data.colorID=Balck;
		}
		True_Color_Order[NUM_Flag-1]=Pi_Data.colorID;//将识别到的颜色按顺序序号存储在实际数组中	
		TRUE_I[Pi_Data.colorID-1]=0;
		TIME+=1;	
		Groy_Flag=0;
	}
	//第四次识别时将第五个颜色直接填入
	if(TIME>=4)
	{
		for(int i=0;i<5;i++)
		{
			if(TRUE_I[i]!=0)
			{
				True_Color_Order[4]=TRUE_I[i];
				break;
			}
		}
	}
}

//主要任务部分
//void Main_Task_Part(void *arg)
//{
//	/*****
//	1.先扫ABC的二维码完成冠亚季奖杯的摆放
//	2.完成冠亚季奖杯放置后到五个颜色顺序二维码前扫码
//	3.再分别取到五个颜色物料放置好
//	4.最后直接回家
//	*****/
//	while(1)
//	{
//		if(Main_Flag==Task_Ing)
//		{
//			Yaw_Zero();			
//			Contral_Servo(0);
///*****起始点出发先完成任务二*****/
//			Contral_Car(Right,1.30,0,150,150,D_TIM1); 
//			Contral_Car(Front,2.60,0,150,150,D_TIM1);
//			Contral_Servo(1);
//			
///*****等待车身平稳开始扫描二维码*****/
//			vTaskDelay(1100);
///*****抵达扫二维码位置扫码*****/
//			Get_QR();			
///*****抵达第一个字母物料处*****/
//			Contral_Car(Front,2.60,0,150,150,D_TIM1);
//			Contral_Servo(2);//恢复回位置
//			Contral_Turn_Car(Turn_R,70);
//			Contral_Car(Front,1.56,0,80,80,D_TIM1);
//			vTaskDelay(3000);	
//			Catch_Material();//抓取物料
//			Contral_Car(Left,0.30,0,150,150,D_TIM1); 
//			Contral_Servo(2);//恢复回位置
//			Contral_Pan(D_2);
//			Contral_Turn_Car(Turn_R1,20);	
////			Wait_Car_Stop();//等待车身停止信号
///*****抵达第二个字母物料处*****/
//			Contral_Car(Front,1.80,0,80,80,D_TIM1);
////			Wait_Car_Stop();//等待车身停止信号
//			vTaskDelay(2000);				
//			Catch_Material();//抓取物料
//			Contral_Car(Left,0.12,0,150,150,D_TIM1); 
//			Contral_Servo(2);//恢复回位置
//			Contral_Pan(D_4);
//			Contral_Turn_Car(Turn_R2,20);	
////			Wait_Car_Stop();//等待车身停止信号			
///*****抵达第三个字母物料处*****/
//			Contral_Car(Front,3.44,0,80,80,D_TIM1);
////			Wait_Car_Stop();//等待车身停止信号
//			vTaskDelay(3000);
//			Catch_Material();//抓取物料
//			Beep_ON();
////			vTaskDelay(3000);
//			Contral_Pan(D_6);
//			Contral_Servo(5);//机械臂伸出圆环识别
//			Contral_Car_Turn_1(Left,180);
//			
////			Wait_Car_Stop();//等待车身停止信号
//			Contral_Car(Front,4.29,0,150,150,D_TIM1);
///*****抵达亚军位置加上圆环调整车身并且机械臂放置物料B环节*****/
//			vTaskDelay(3500);
//			//显示角度信息
//			TJCPrintf("n5.val=%.f",ANGle*100);		
//			
//			Adjust_Car_1();	
//			Task2_Pan(B);			
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
////			Wait_Car_Stop();//等待车身停止信号
//			vTaskDelay(2500);
//			Contral_Servo(5);//机械臂伸出圆环识别			
///*****抵达冠军位置加上圆环调整车身并且机械臂放置物料A环节*****/
//			Contral_Turn_Car(Front_0,3512);	
//			vTaskDelay(2000);			
////			Wait_Car_Stop();//等待车身停止信号
//			Adjust_Car();	
//			Task2_Pan(A);				
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
////			Wait_Car_Stop();//等待车身停止信号
//			vTaskDelay(2500);		
//			Contral_Servo(5);//机械臂伸出圆环识别
//			//抵达季军位置加上圆环调整车身并且机械臂放置物料C环节
//			ADJUST_CAR();
//			if(Adjust_Flag==1)
//			{
//				Contral_Turn_Car(Front_0,Put_S2);			
//				Adjust_Flag=0;
//			}
//			else
//			{
//				Contral_Turn_Car(Front_0,Put_S1);							
//			}	
//			vTaskDelay(2000);						
//			Adjust_Car_1();				
////			Wait_Car_Stop();//等待车身停止信号	
//			TJCPrintf("n5.val=%.f",ANGle*100);					
//			Task2_Pan(C);				
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
////			Wait_Car_Stop();//等待车身停止信号
//			vTaskDelay(2500);	
//			Contral_Car(Right,0.4,0,140,140,D_TIM1); 


//			
///*****任务二完成，开始执行任务一*****/
//			vTaskDelay(1700);	
//			Contral_Car_Turn_0(Left,90);
//			vTaskDelay(1200);				
//			TJCPrintf("n5.val=%.f",ANGle*100);					
//			Contral_Car(Front,5.75,0,150,150,D_TIM1);
//			Contral_Pan(D_0);
//			Contral_Servo(6);
//			
//			vTaskDelay(4200);				

//			Contral_Car_Turn_0(Right,-90);	
//			vTaskDelay(1200);				
//			TJCPrintf("n5.val=%.f",ANGle*100);								
//			Contral_Car(Front,1.15,0,150,150,D_TIM1);		
//			
//			Get_QR();			
//			Contral_Car(Right,0.55,0,150,150,D_TIM1);
//			Contral_Servo(7);//恢复回位置
//			Contral_Car(Front,1.86,0,80,80,D_TIM1);
//			vTaskDelay(4500);	
//			Catch_Color_Order();//识别颜色
//			Catch_Material();//抓取物料
//			Wait_Servo_Stop();//等待机械臂动作停止
//			Catch2_Color_Order();//二次识别黑白	
//			TJCPrintf("n6.val=%d",True_Color_Order[0]);											
//			Contral_Pan(D_2);
//			Contral_Servo(8);//恢复回位置
//			
//			Contral_Turn_Car(Turn_L1,20);			
//			Contral_Car(Front,1.85,0,80,80,D_TIM1);
//			vTaskDelay(4500);			
////			Wait_Car_Stop();//等待车身停止信号
//			Catch_Color_Order();//识别颜色		
//			Catch_Material();//抓取物料				
//			Wait_Servo_Stop();//等待机械臂动作停止
//			Catch2_Color_Order();//二次识别黑白
//			TJCPrintf("n7.val=%d",True_Color_Order[1]);														
//			Contral_Pan(D_4);			
//			Contral_Servo(8);//恢复回位置
//	
//			Contral_Turn_Car(Turn_L2,20);			
//			Contral_Car(Front,2.20,0,80,80,D_TIM1);
//			vTaskDelay(4500);			
////			Wait_Car_Stop();//等待车身停止信号
//			Catch_Color_Order();//识别颜色		
//			Catch_Material();//抓取物料	
//			Wait_Servo_Stop();//等待机械臂动作停止
//			Catch2_Color_Order();//二次识别黑白			
//			TJCPrintf("n8.val=%d",True_Color_Order[2]);																	
//			Contral_Pan(D_6);			
//			Contral_Servo(8);//恢复回位置
//						
//			Contral_Turn_Car(Turn_L3,20);			
//			Contral_Car(Front,2.00,0,80,80,D_TIM1);
//			vTaskDelay(4500);			
////			Wait_Car_Stop();//等待车身停止信号
//			Catch_Color_Order();//识别颜色		
//			Catch_Material();//抓取物料	
//			Wait_Servo_Stop();//等待机械臂动作停止
//			Catch2_Color_Order();//二次识别黑白
//			TJCPrintf("n9.val=%d",True_Color_Order[3]);																							
//			Contral_Pan(D_8);			
//			Contral_Servo(8);//恢复回位置	

//			Contral_Turn_Car(Turn_L4,20);			
//			
//			Contral_Car(Front,2.05,0,80,80,D_TIM1);
//			//第二次显示
//			vTaskDelay(2500);
//			now_angle=ANGle;
//			TJCPrintf("n5.val=%.f",now_angle*100);					
//			
////			Wait_Car_Stop();//等待车身停止信号
//			vTaskDelay(2800);			
//			Catch_Material();//抓取物料	
//			Wait_Servo_Stop();//等待机械臂动作停止
//			Contral_Pan(D_9);		
//			TJCPrintf("n10.val=%d",True_Color_Order[4]);																							
//			Contral_Servo(5);//机械臂伸出圆环识别						
//			vTaskDelay(1000);
//			
//			Contral_Car_Turn_0(Right,-(now_angle-91.095));						
//			vTaskDelay(2000);						
//			TJCPrintf("n5.val=%.f",ANGle*100);					
//			
//			Contral_Car(Front,1.63,0,150,150,D_TIM1);	
//			vTaskDelay(3000);
//			Contral_Car_Turn_0(Right,-90);						
//			vTaskDelay(1100);
//			TJCPrintf("n5.val=%.f",ANGle*100);					
//			
//			//放a
//			Contral_Car(Front,3.53,0,150,150,D_TIM1);	
//			vTaskDelay(3000);			
//			Contral_Car_Turn_0(Right,-90);						
//			vTaskDelay(2000);
//			TJCPrintf("n5.val=%.f",ANGle*100);					
//			ADJUST_CAR1();//二次调整
//			Adjust_Car_2();
//			Task1_Pan(Order_5[Pi_Data.QR_Result-1][a]);
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
//			Contral_Servo(5);//机械臂伸出圆环识别			
//			vTaskDelay(1600);			
//			
//			//放b			
//			Contral_Car(Right,1.18,0,140,140,D_TIM1);			
//			Contral_Car(Back,0.80,0,150,150,D_TIM1);	
//			vTaskDelay(3500);			
//			ADJUST_CAR1();//二次调整			
//			Adjust_Car();
//			Task1_Pan(Order_5[Pi_Data.QR_Result-1][b]);		
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
//			Contral_Servo(5);//机械臂伸出圆环识别			
//			vTaskDelay(1600);			

//			//放c			
//			Contral_Car(Back,2.68,0,150,150,D_TIM1);	
//			Contral_Car(Left,1.16,0,125,125,D_TIM1); 			
//			vTaskDelay(4000);			
//			ADJUST_CAR1();//二次调整
//			Adjust_Car_1();
//			Task1_Pan(Order_5[Pi_Data.QR_Result-1][c]);		
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
//			Contral_Servo(5);//机械臂伸出圆环识别			
//			vTaskDelay(1600);			

//			//放d
//			Contral_Car(Right,1.23,0,140,140,D_TIM1);
//			Contral_Car(Back,0.37,0,150,150,D_TIM1);	
//			ADJUST_CAR1();//二次调整
//			Adjust_Car();
//			Task1_Pan(Order_5[Pi_Data.QR_Result-1][d]);		
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
//			Contral_Servo(5);//机械臂伸出圆环识别			
//			vTaskDelay(1600);			

//			//放e
//			Contral_Car(Back,1.99,0,150,150,D_TIM1);	
//			Contral_Car(Left,0.29,0,140,140,D_TIM1); 
//			ADJUST_CAR1();//二次调整
//			Adjust_Car();
//			Task1_Pan(Order_5[Pi_Data.QR_Result-1][e]);	
//			Contral_Car(Left,0.2,0,140,140,D_TIM1); 
//			Contral_Car(Right,0.2,0,140,140,D_TIM1); 
//			vTaskDelay(1000);			
//			Contral_Servo(9);
//			Contral_Servo(5);//机械臂伸出圆环识别			
//			vTaskDelay(1600);			

//			Contral_Car(Right,2.10,0,140,140,D_TIM1);
//			Contral_Car(Front,3.48,0,150,150,D_TIM1);	
//			Contral_Car(Right,1.35,0,140,140,D_TIM1);
//			
//			
//			/*****最后完成任务跳出循环*****/
//			Main_Flag=Task_Over;
//		}
//		//最后完成任务执行的循环部分
//		else if(Main_Flag==Task_Over)
//		{
//			
//			vTaskDelay(10);
//		}
//	}
//}

