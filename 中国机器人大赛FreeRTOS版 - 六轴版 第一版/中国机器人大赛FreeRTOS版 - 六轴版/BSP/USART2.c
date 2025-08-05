#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>
#include "USART2.h"
#include <string.h>
#include <stddef.h>

#define STR_LENGTH 100

typedef struct
{
	uint16_t Head;
	uint16_t Tail;
	uint16_t Lenght;
	uint8_t  Ring_data[RINGBUFF_LEN];
}RingBuff_t;

RingBuff_t ringBuff;	//创建一个ringBuff的缓冲区


void USART2_Init(uint32_t Bound)
{
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);	//USART2时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	  //GPIOA时钟
	
	/*GPIO初始化配置*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//PA2为TX
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//PA3为RX
	
	/*USART初始化配置*/
	USART_InitTypeDef USART_InitStructure;					
	USART_InitStructure.USART_BaudRate = Bound;				              //波特率设置
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //不提供流控  
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;	//收发模式
	USART_InitStructure.USART_Parity = USART_Parity_No;		          //无校验位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;	        //1个停止位
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;     //字节长度为8bit
	USART_Init(USART2, &USART_InitStructure);				                //赋值结构体，初始化配置USART2
	
	/*开启相关中断*/
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);			
	
	/*NVIC优先级分级*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//NVIC分组2
	
	/*NVIC中断初始化配置*/
	NVIC_InitTypeDef NVIC_InitStructure;					
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;		  //中断通道指定为USART2
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			  //确定使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 4;		//主优先级为3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;		      //次优先级为3
	NVIC_Init(&NVIC_InitStructure);							          
	
	/*USART使能*/
	USART_Cmd(USART2, ENABLE);								//使能USART2	
}

//发送一个字节
void Serial_SendByte_USART2(uint8_t Byte)
{
	USART_SendData(USART2, Byte);	                                 //发送Byte数据	
	while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET) //等待发送完成	
	{
		vTaskDelay(10);
	} 
}

//发送一个字符串
void Serial_SendString_USART2(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//遇到结束字符串停止发送
	{
		Serial_SendByte_USART2(String[i]);		
	}
}

//发送一个数组
void Serial_SendArray_USART2(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		
	{
		USART_SendData(USART2,Array[i]);
		vTaskDelay(50);
	}
}

//次方函数
uint32_t Serial_Pow_USART2(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//设置初始结果为1
	while (Y --)			//执行Y次
	{
		Result *= X;		//将X累次到结果
	}
	return Result;
}
//串口发送数字
void Serial_SendNumber_USART2(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		
	{
		Serial_SendByte_USART2(Number / Serial_Pow_USART2(10, Length - i - 1) % 10 + '0');	//依次发送每位数据
	}
}

void Uart2Send(unsigned char *p_data, unsigned int uiSize)//串口2数据发送
{	
	unsigned int i;
	for(i = 0; i < uiSize; i++)
	{
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);//判断数据发送是否完成
		USART_SendData(USART2, *p_data++);//串口2数据发送		
	}
	while(USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET);
}

////使用printf需要重定向的底层函数
//int fputc(int ch, FILE *f)
//{
//	Serial_SendByte_USART3(ch);			//将printf重定向到自己的底层发送函数
//	return ch;
//}

////封装好的Printf函数
//void Serial_Printf(char *format, ...)
//{
//	char String[100];				
//	va_list arg;					
//	va_start(arg, format);			
//	vsprintf(String, format, arg);	
//	va_end(arg);					
//	Serial_SendString_USART3(String);		
//}

/********************************************************
函数名：  	TJC_SendData
作者：    	
日期：    	2024.08.18
功能：    	向串口打印数据,需要制定发送的字符串长度
输入参数：	
返回值： 		
修改记录：
**********************************************************/
void TJC_SendData(uint8_t *data, uint16_t len)
{
	while(len--)
	{
		//等待发送数据寄存器为空		
		USART_SendData(USART2, *data++);
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET);
	}
}

/********************************************************
函数名：  	TJCPrintf
作者：    	wwd
日期：    	2022.10.08
功能：    	向串口打印数据,使用前请将USART_SCREEN_write这个函数改为你的单片机的串口发送单字节函数
输入参数：	0参考printf
返回值： 		打印到串口的数量
修改记录：
**********************************************************/

void TJCPrintf(const char *str, ...)
{
	uint8_t end = 0xff;
	char buffer[STR_LENGTH+1];  // 数据长度
	va_list arg_ptr;
	va_start(arg_ptr, str);
	int len = vsnprintf(buffer, STR_LENGTH+1, str, arg_ptr);
	va_end(arg_ptr);
	for(int i = 0; i < len; i++)
	{
		Serial_SendByte_USART2(buffer[i]);
	}
	
	Serial_SendByte_USART2(end);//这个函数改为你的单片机的串口发送单字节函数
	Serial_SendByte_USART2(end);
	Serial_SendByte_USART2(end);
}


/********************************************************
函数名：  	initRingBuff
作者：
日期：    	2022.10.08
功能：    	初始化环形缓冲区
输入参数：
返回值： 		void
修改记录：
**********************************************************/
void initRingBuff(void)
{
  //初始化相关信息
  ringBuff.Head = 0;
  ringBuff.Tail = 0;
  ringBuff.Lenght = 0;
}


/********************************************************
函数名：  	writeRingBuff
作者：
日期：    	2022.10.08
功能：    	往环形缓冲区写入数据
输入参数：
返回值： 		void
修改记录：
**********************************************************/
void writeRingBuff(uint8_t data)
{
  if(ringBuff.Lenght >= RINGBUFF_LEN) //判断缓冲区是否已满
  {
    return ;
  }
  ringBuff.Ring_data[ringBuff.Tail]=data;
  ringBuff.Tail = (ringBuff.Tail+1)%RINGBUFF_LEN;//防止越界非法访问
  ringBuff.Lenght++;
}

/********************************************************
函数名：  	deleteRingBuff
作者：
日期：    	2022.10.08
功能：    	删除串口缓冲区中相应长度的数据
输入参数：		要删除的长度
返回值： 		void
修改记录：
**********************************************************/
void deleteRingBuff(uint16_t size)
{
	if(size >= ringBuff.Lenght)
	{
	    initRingBuff();
	    return;
	}
	for(int i = 0; i < size; i++)
	{

		if(ringBuff.Lenght == 0)//判断非空
		{
		initRingBuff();
		return;
		}
		ringBuff.Head = (ringBuff.Head+1)%RINGBUFF_LEN;//防止越界非法访问
		ringBuff.Lenght--;
	}
}

/********************************************************
函数名：  	read1BFromRingBuff
作者：
日期：    	2022.10.08
功能：    	从串口缓冲区读取1字节数据
输入参数：		position:读取的位置
返回值： 		所在位置的数据(1字节)
修改记录：
**********************************************************/
uint8_t read1BFromRingBuff(uint16_t position)
{
	uint16_t realPosition = (ringBuff.Head + position) % RINGBUFF_LEN;

	return ringBuff.Ring_data[realPosition];
}

/********************************************************
函数名：  	getRingBuffLenght
作者：
日期：    	2022.10.08
功能：    	获取串口缓冲区的数据数量
输入参数：
返回值： 		串口缓冲区的数据数量
修改记录：
**********************************************************/
uint16_t getRingBuffLenght()
{
	return ringBuff.Lenght;
}

/********************************************************
函数名：  	isRingBuffOverflow
作者：
日期：    	2022.10.08
功能：    	判断环形缓冲区是否已满
输入参数：
返回值： 		1:环形缓冲区已满 , 2:环形缓冲区未满
修改记录：
**********************************************************/
uint8_t isRingBuffOverflow()
{
	return ringBuff.Lenght == RINGBUFF_LEN;
}


#if !defined(__MICROLIB)
//不使用微库的话就需要添加下面的函数
#if (__ARMCLIB_VERSION <= 6000000)
//如果编译器是AC5  就定义下面这个结构体
struct __FILE
{
	int handle;
};
#endif

FILE __stdout;

//定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
	x = x;
}
#endif

/******** 串口2 中断服务函数 ***********/
void USART2_IRQHandler(void)
{
	if(USART_GetITStatus(USART2, USART_IT_RXNE) == SET)//判断是不是真的有中断发生
	{
		writeRingBuff(USART_ReceiveData(USART2));
		USART_ClearITPendingBit(USART2, USART_IT_RXNE); //已经处理就清楚标志位 
	}  
}
