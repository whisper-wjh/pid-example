#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

uint8_t Serial2_TxPacket[4];				//FF 01 02 03 04 FE
uint8_t Serial2_RxPacket[11];
uint8_t Serial2_RxFlag;
float Roll,Pitch,Yaw;/*角度信息，如果只需要整数可以改为整数类型*/


void Serial2_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = 9600;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART2, &USART_InitStructure);
	
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	
	USART_Cmd(USART2, ENABLE);
}

void Serial2_SendByte(uint8_t Byte)
{
	USART_SendData(USART1, Byte);
	while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
}

void Serial2_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial2_SendByte(Array[i]);
	}
}

void Serial2_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)
	{
		Serial2_SendByte(String[i]);
	}
}

uint32_t Serial2_Pow(uint32_t X, uint32_t Y)
{
	uint32_t Result = 1;
	while (Y --)
	{
		Result *= X;
	}
	return Result;
}

void Serial2_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial2_SendByte(Number / Serial2_Pow(10, Length - i - 1) % 10 + '0');
	}
}

//int fputc(int ch, FILE *f)
//{
//	Serial2_SendByte(ch);
//	return ch;
//}

//void Serial_Printf(char *format, ...)
//{
//	char String[100];
//	va_list arg;
//	va_start(arg, format);
//	vsprintf(String, format, arg);
//	va_end(arg);
//	Serial2_SendString(String);
//}


void Serial2_SendPacket(void)
{
	Serial2_SendByte(0xFF);
	Serial2_SendArray(Serial2_TxPacket, 4);
	Serial2_SendByte(0xFE);
}

uint8_t Serial2_GetRxFlag(void)
{
	if (Serial2_RxFlag == 1)
	{
		Serial2_RxFlag = 0;
		return 1;
	}
	return 0;
}

void USART2_IRQHandler(void)
{
	static uint8_t RxState = 0;
	static uint8_t pRxPacket = 0;
	uint8_t i, sum = 0;
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
	{
		uint8_t RxData = USART_ReceiveData(USART2);
		
		if (RxState == 0)
		{
			if (RxData == 0x55)
			{
				Serial2_RxPacket[pRxPacket] = RxData;
				RxState = 1;
				pRxPacket = 1;
			}
		}
		else if(RxState == 1)
		{
			if (RxData == 0x53)	/*判断数据内容，修改这里可以改变要读的数据内容，0x53为角度输出*/
			{
				Serial2_RxPacket[pRxPacket] = RxData;
				RxState = 2;
				pRxPacket = 2; //进入下一状态
			}
		}
		else if (RxState == 2)
		{
			Serial2_RxPacket[pRxPacket] = RxData;
			pRxPacket ++;
			if (pRxPacket == 11)
			{
				for(i=0;i<10;i++)
				{
					sum = sum + Serial2_RxPacket[i]; //计算校验和
				}
				if(sum == Serial2_RxPacket[10])		//校验成功
				{
					/*计算数据，根据数据内容选择对应的计算公式*/
					Roll = ((int16_t) ((int16_t) Serial2_RxPacket[3] << 8 | (int16_t) Serial2_RxPacket[2])) / 32768.0f * 180.0f;
					Pitch = ((int16_t) ((int16_t) Serial2_RxPacket[5] << 8 | (int16_t) Serial2_RxPacket[4])) / 32768.0f * 180.0f;
					Yaw = ((int16_t) ((int16_t) Serial2_RxPacket[7] << 8 | (int16_t) Serial2_RxPacket[6])) / 32768.0f * 180.0f;
				}
				RxState = 0;
				pRxPacket = 0; //读取完成，回到最初状态，等待包头
				}
		}
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
	}
}
