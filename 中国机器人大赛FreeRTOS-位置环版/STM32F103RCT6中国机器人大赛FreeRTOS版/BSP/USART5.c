#include "USART5.h"

#define HEADER_FLAG_COLOR 0xFF
#define HEADER_FLAG_RING  0xEE
#define END_FLAG          0xFE

#define HEADER_FLAG_C     0xFF
#define END_FLAG_C        0xFE


void UART5_Init(uint32_t Bound)
{
	/*����ʱ��*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART5, ENABLE);	//USART5ʱ��
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_GPIOD, ENABLE);	  //GPIOAʱ��
	
	/*GPIO��ʼ������*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);					//PA2ΪTX
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_InitStructure);					//PA3ΪRX
	
	/*USART��ʼ������*/
	USART_InitTypeDef USART_InitStructure;					
	USART_InitStructure.USART_BaudRate = Bound;				              //����������
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //���ṩ����  
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;	//�շ�ģʽ
	USART_InitStructure.USART_Parity = USART_Parity_No;		          //��У��λ
	USART_InitStructure.USART_StopBits = USART_StopBits_1;	        //1��ֹͣλ
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;     //�ֽڳ���Ϊ8bit
	USART_Init(UART5, &USART_InitStructure);				                //��ֵ�ṹ�壬��ʼ������USART2
	
	/*��������ж�*/
	USART_ITConfig(UART5, USART_IT_RXNE, ENABLE);			
	
	/*NVIC���ȼ��ּ�*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);			//NVIC����2
	
	/*NVIC�жϳ�ʼ������*/
	NVIC_InitTypeDef NVIC_InitStructure;					
	NVIC_InitStructure.NVIC_IRQChannel = UART5_IRQn;		  //�ж�ͨ��ָ��ΪUSART3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			  //ȷ��ʹ��
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;		//�����ȼ�Ϊ3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;		      //�����ȼ�Ϊ2
	NVIC_Init(&NVIC_InitStructure);							          
	
	/*USARTʹ��*/
	USART_Cmd(UART5, ENABLE);								//ʹ��USART5
	
}
//����һ���ֽ�
void Serial_SendByte_UART5(uint8_t Byte)
{
	USART_SendData(UART5, Byte);	                                 //����Byte����	
	while (USART_GetFlagStatus(UART5, USART_FLAG_TXE) == RESET);  //�ȴ��������	
}

//����һ���ַ���
void Serial_SendString_UART5(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)//���������ַ���ֹͣ����
	{
		Serial_SendByte_UART5(String[i]);		
	}
}

//����һ������
void Serial_SendArray_UART5(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)		
	{
		USART_SendData(UART5,Array[i]);
		vTaskDelay(50);
	}
}

//�η�����
uint32_t Serial_Pow_UART5(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;	//���ó�ʼ���Ϊ1
	while (Y --)			//ִ��Y��
	{
		Result *= X;		//��X�۴ε����
	}
	return Result;
}

//���ڷ�������
void Serial_SendNumber_UART5(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)		
	{
		Serial_SendByte_UART5(Number / Serial_Pow_UART5(10, Length - i - 1) % 10 + '0');	//���η���ÿλ����
	}
}

uint8_t C_Data[7];  // 存储数据部分
extern uint8_t Flag_Color;
extern uint8_t Flag_Ring;
extern uint8_t Flag_Exit;
extern uint8_t Flag_QR;

typedef struct {
    uint8_t header;  // 0xFF
    uint8_t mode;
    uint16_t data1;  // 小端格式
    uint16_t data2;
    uint16_t data3;  // 仅颜色模式使用
    uint8_t footer;  // 0xFE
} SerialPacket;

//结构体初始化
SerialPacket USART5_P;
struct PI_DATA Pi_Data={0,0,0,0,0,0};

/********串口5中断服务函数***********/
void UART5_IRQHandler(void)
{
    static uint8_t RxFlag = 0;
    static uint8_t Num = 0;

    if (USART_GetITStatus(UART5, USART_IT_RXNE) == SET)
    {
        uint8_t RxData=USART_ReceiveData(UART5);

        // 起始帧识别
        if (RxFlag ==0&&RxData == 0xFF)
        {
          RxFlag=1;
          Num=0;
        }
        else if(RxFlag==1)
        {
            if(RxData==0xFE)
            {
              RxFlag=2;  // 帧结束
            }
            else
            {
                if(Num<sizeof(C_Data))
                {
                  C_Data[Num++]= RxData;
                }
                else
                {
                  RxFlag=0;  // 防止缓冲区溢出
                }
            }
        }
        // 收到完整一帧数据，处理数据
        if(RxFlag==2)
        {
          USART5_P.mode=C_Data[0];
           switch (USART5_P.mode)
           {
             case 0x01: // 圆环识别成功
                if (Num >= 5)
									{
										USART5_P.data1 = C_Data[1] | (C_Data[2] << 8);
										USART5_P.data2 = C_Data[3] | (C_Data[4] << 8);
										Pi_Data.RingX = USART5_P.data1;
										Pi_Data.RingY = USART5_P.data2;
										OLED_ShowNum(2, 1, Pi_Data.RingX, 3);
										OLED_ShowNum(2, 5, Pi_Data.RingY, 3);
										Flag_Ring=Ring_OK;
									}
									break;
							case 0x02: // 颜色识别成功
									if (Num >= 7)
									{
										USART5_P.data1 = C_Data[1] | (C_Data[2] << 8);
										USART5_P.data2 = C_Data[3] | (C_Data[4] << 8);
										USART5_P.data3 = C_Data[5] | (C_Data[6] << 8);
										Pi_Data.colorID = USART5_P.data1;
										Pi_Data.colorX  = USART5_P.data2;
										Pi_Data.colorY  = USART5_P.data3;
										OLED_ShowNum(3, 1, Pi_Data.colorID, 2);
										OLED_ShowNum(3, 4, Pi_Data.colorX, 3);
										OLED_ShowNum(3, 8, Pi_Data.colorY, 3);
										Flag_Color=Color_OK;
									}
									break;
							case 0x04: // 二维码识别成功
									if (Num>=3)
									{
										USART5_P.data1 = C_Data[1] | (C_Data[2] << 8);
										Pi_Data.QR_Result = (uint8_t)(USART5_P.data1 & 0xFF);  // 仅取低字节
//										OLED_ShowNum(4, 1, Pi_Data.QR_Result, 2);
										Flag_QR=QR_OK;
									}
									break;
							case 0x05: // 圆环识别超时
									Flag_Ring=Ring_TimeOut;
									OLED_ShowString(2, 1, "Ring Timeout");
									break;
							case 0x06: // 颜色识别超时
									Flag_Color=Color_TimeOut;
									OLED_ShowString(3, 1, "Color Timeout");
									break;
							case 0x07: // 二维码超时或失败
									Flag_QR=QR_TimeOut;
//									OLED_ShowString(4, 1, "QR Fail");
									break;
							case 0x03: // 主动退出（一般不太需要用到）
									Flag_Exit=1;
									break;
							default:
									// 未知指令可加入错误处理
									break;
					}
					// 重置状态
					RxFlag = 0;
					Num = 0;
			}

			USART_ClearITPendingBit(UART5, USART_IT_RXNE);
	}
}
