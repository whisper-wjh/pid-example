#include "stm32f10x.h"                  // Device header
//#include "PID.h"
#include "Car.h"


int oppoa5 =0;
float error = 0;

void XunJi_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	

	GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode =GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	Car_Init();
	
}

#define D1 GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)
#define D2 GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_7)
#define D3 GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0)
#define D4 GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1)
#define D5 GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_13) 
#define D6 GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_14) 
#define D7 GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4)
#define D8 GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_5)

int Fan(int D)
{
	if(D == 0)
	{
		D = 1;
	}
	else
	{
		D = 0;
	}
	return D;
}

int Read(void)//D1是从左往右第一个传感器，一共有8个传感器
{
	int val= 0, p;
    //val += Fan(D1) * 10000000;
    val += Fan(D2) * 100000;
    val += Fan(D3) * 10000;
    val += Fan(D4) * 1000;
    val += Fan(D5) * 100;
    val += Fan(D6) * 10;
    val += Fan(D7) * 1;
    //val += Fan(D8);
    p = val;
    val = 0;
    return p;
}

uint8_t Left_Value(void)
{
	uint8_t value = 0;
	value = Fan(D1) + Fan(D2) + Fan(D3) + Fan(D4);
	return value;
}

uint8_t Right_Value(void)
{
	uint8_t value = 0;
	value = Fan(D5) + Fan(D6) + Fan(D7) + Fan(D8);
	return value;
}

float xunji(void)
{
	int oppoa5 =0;
	float error = 0;
	oppoa5 = Read();
	switch (oppoa5)
	{
		case 111111 : error = 0;    break;
		case 100000 : error = -0.5; break;
		case 110000 : error = -0.5; break; 
		case 10000  : error = -0.4; break;
		case 11000  : error = -0.3; break;
		case 1000   : error = -0.2; break;
		case 1100   : error = -0.05;break;
		case 110    : error = 0.3;  break;
		case 100    : error = 0.2;  break;
		case 11     : error = 0.5;  break;
		case 10     : error = 0.4;  break;
		case 1      : error = 0.6;  break;
		case 0      : error = 0;    break;
	}
	return error;
}
	

