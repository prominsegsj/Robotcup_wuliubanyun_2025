#include "stm32f10x.h"                  // Device header
#include "HWT101_BSP.h"

#define ACC_UPDATE		0x01
#define GYRO_UPDATE		0x02
#define ANGLE_UPDATE	0x04
#define MAG_UPDATE		0x08
#define READ_UPDATE		0x80
float ANGle=0;
static volatile char s_cDataUpdate = 0;
static void SensorUartSend(uint8_t *p_data, uint32_t uiSize);
static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum);
static void Delayms(uint16_t ucMs);
static DelaymsCb p_WitDelaymsFunc = NULL;

/*
实现逻辑是：HWT101实时回传信息，通过：
WitSerialDataIn(ucTemp);//接收到的数据传入WitSerialDataIn函数中 （当前的通讯方式为默认的普通串口通讯进行数据处理）--》
CopeWitData(s_ucWitDataBuff[1], usData, 4); （接受一次完数据包之后通过这个函数将数据更新出来并且将更新好的数据进行回传标识）--》
static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum)//传感器数据升级 （更新标志位显示）--》
int HWT101_work(void)//HWT101最终的数据工作函数
控制HWT101清零等数据操作通过：
WitStartIYAWCali() != WIT_HAL_OK （先通过这个最上层的应用函数指定要给模块的功能指令还有发送指定的数据包）--》
int32_t WitWriteReg(uint32_t uiReg, uint16_t usData) （再通过这个判断使用默认的串口通讯方式发送数据包）--》
p_WitSerialWriteFunc(ucBuff, 5); （再调用底层的回调函数发送信息）
*/

void HWT101_Init(void)
{
	WitInit(WIT_PROTOCOL_NORMAL, 0x50);//初始化标准协议，设置设备地址
	WitSerialWriteRegister(SensorUartSend);//注册写回调函数
	WitRegisterCallBack(SensorDataUpdata);//注册获取传感器数据回调函数   串口2接收数据调用SensorDataUpdata函数	
	WitDelayMsRegister(Delayms);//注册延时回调函数
}

int HWT101_work(void)//HWT101最终的数据工作函数
{
	float fAcc[3], fGyro[3], fAngle[3]; //定义float数组为下面计算输出做准备
	int i;
	while (1)//循环语句
	{
		vTaskDelay(5);
		
		if(s_cDataUpdate)//在注册获取传感器数据回调函数会对变量进行赋值
		{
			for(i = 0; i < 3; i++)//for循环待i不符合条件时跳出for循环
			{
				fAcc[i] = sReg[AX+i] / 32768.0f * 16.0f;//算法公式
				fGyro[i] = sReg[GX+i] / 32768.0f * 2000.0f;//算法公式
				fAngle[i] = sReg[Roll+i] / 32768.0f * 180.0f;//算法公式
			}
			if(s_cDataUpdate & ACC_UPDATE)//判断不为0就执行下面的语句
			{
//				Serial_Printf_USART1("acc:%.3f %.3f %.3f\r\n", fAcc[0], fAcc[1], fAcc[2]);//打印对应的数据出来
				s_cDataUpdate &= ~ACC_UPDATE;//s_cDataUpdate和~ACC_UPDATE与运算后赋值给s_cDataUpdate
			}
			if(s_cDataUpdate & GYRO_UPDATE)//以下几行代码同上
			{
//				Serial_Printf_USART1("gyro:%.3f\r\n", fGyro[2]);
				s_cDataUpdate &= ~GYRO_UPDATE;
			}
			if(s_cDataUpdate & ANGLE_UPDATE)
			{			
				ANGle=fAngle[2];
				OLED_ShowNum(3,1,fAngle[2],3);
//				Serial_Printf_USART1("angle:%.3f  \r\n", fAngle[2]);	
				s_cDataUpdate &= ~ANGLE_UPDATE;
			}
			if(s_cDataUpdate & MAG_UPDATE)
			{
				//printf("mag:%d %d %d\r\n", sReg[HX], sReg[HY], sReg[HZ]);
				s_cDataUpdate &= ~MAG_UPDATE;
			}
		}
	}
}

static void SensorUartSend(uint8_t *p_data, uint32_t uiSize)//传感器串口发送
{
	Uart3Send(p_data, uiSize);//串口3发送
}

static void Delayms(uint16_t ucMs)//延时函数
{
	vTaskDelay(ucMs);
}

static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum)//传感器数据升级
{
	int i;
    for(i = 0; i < uiRegNum; i++)
    {
        switch(uiReg)//判断uiReg的数据是什么来进行选择对应的操作
        {
//            case AX:
//            case AY:
            case AZ:
				s_cDataUpdate |= ACC_UPDATE;//s_cDataUpdate变量和ACC_UPDATE变量或运算后的结果再把结果赋值给s_cDataUpdate，如s_cDataUpdate=s_cDataUpdate|和ACC_UPDATE
            break;
//            case GX:
//            case GY:
            case GZ:
				s_cDataUpdate |= GYRO_UPDATE;
            break;
//            case HX:
//            case HY:
            case HZ:
				s_cDataUpdate |= MAG_UPDATE;
            break;
//            case Roll:
//            case Pitch:
            case Yaw:
				s_cDataUpdate |= ANGLE_UPDATE;
            break;
            default:
				s_cDataUpdate |= READ_UPDATE;
			break;
        }
		uiReg++;
    }
}
