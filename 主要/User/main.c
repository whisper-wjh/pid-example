#include "stm32f10x.h"                  // Device header
#include <math.h>
#include "Delay.h"
#include "stdio.h"
#include "OLED.h"
#include "MPU6050.h"
#include "inv_mpu.h"
#include "Car.h"
#include "LED.h"
#include "XunJi.h"
#include "Timer.h"
#include "PID.h"
#include "Serial.h"
#include "Serial2.h"
#include "Encoder.h"

#define EPSILON 0.0001

float Left_Speed, Left_Location;
float Right_Speed, Right_Location;
uint8_t turn_flag = 1;


PID_t Left_Inner = {
	.Kp = 1.2,
	.Ki = 0.8,
	.Kd = 0,
	.OutMax = 1000,
	.OutMin = -1000,
};

PID_t Left_Outer = {
	.Kp = 50,
	.Ki = 0,
	.Kd = 20,
	.OutMax = 200,
	.OutMin = -200,
};

PID_t Right_Inner = {
	.Kp = 1.2,
	.Ki = 0.8,
	.Kd = 0,
	.OutMax = 1000,
	.OutMin = -1000,
};

PID_t Right_Outer = {
	.Kp = 50,
	.Ki = 0,
	.Kd = 21,
	.OutMax = 200,
	.OutMin = -200,
};

PID_t Yaw_PID = {
	.Kp = 0.72,
	.Ki = 0.,
	.Kd = 1,
	.OutMax = 100,
	.OutMin = -100,
};

int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	Serial_Init();
	Encoder_Init();
	OLED_Init();
	Car_Init();
	Serial2_Init();
	Delay_s(1);
	Timer_Init();
//	Left_Inner.Target = 200;
//	Right_Inner.Target = 200;
//	Left_Outer.Target = 200;
//	Right_Outer.Target = 200;	
	Yaw_PID.Target = 0;
	Serial_RxPacket[2] = 0x01;
	while (1)
	{   	
		OLED_ShowSignedNum(1, 8, Left_Outer.Actual, 4);
		OLED_ShowSignedNum(2, 8, Right_Outer.Actual, 4);
		OLED_ShowSignedNum(3, 8, Serial_RxPacket[2], 4);
		OLED_ShowFNum(1,1,Roll,5,1);
		OLED_ShowFNum(2,1,Pitch,5,1);
		OLED_ShowFNum(3,1,Yaw,5,1);
		Serial_Printf("%f, %f, %f\r\n", Left_Outer.Target, Left_Outer.Actual, Yaw_PID.Out);
		if(Serial_RxPacket[2] == 0x01)
		{
			Left_Outer.Target = 200;
			Right_Outer.Target = 200;
			if((Left_Outer.Actual > Left_Outer.Target - 1 && Left_Outer.Actual < Left_Outer.Target + 1) && (Right_Outer.Actual > Right_Outer.Target - 1 && Right_Outer.Actual < Right_Outer.Target + 1))
			{
				turn_flag = 0;
				Left_Outer.Out = 0;
				Right_Outer.Out = 0;
				Yaw_PID.Target = 90;
				Left_Outer.Actual = 0;
				Right_Outer.Actual = 0;
				Serial_RxPacket[2] = 0x02;
			}
		}
		else if(Serial_RxPacket[2] == 0x02)
		{
			if(Yaw_PID.Actual > 89 && Yaw_PID.Actual < 91)
			{
				turn_flag = 1;
				Left_Location = 0;
				Right_Location = 0;
				Left_Outer.Target = 200;
				Right_Outer.Target = 200;
				Serial_RxPacket[2] = 0x03;
			}
		}
		
//		Serial_Printf("%f, %f\r\n",  Right_Inner.Target, Right_Inner.Actual);
	}
}

void TIM1_UP_IRQHandler(void)
{
	static uint16_t c1, c2;
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		c1 ++;
		c2 ++;
		if(c1 >= 4)
		{
			Left_Speed = Encoder1_Get();
			Left_Location += Left_Speed * 0.01421267;
			
			Left_Inner.Actual = Left_Speed;
			PID_update(&Left_Inner);

			Right_Speed = Encoder2_Get();
			Right_Location += Right_Speed * 0.01421267;
			
			Right_Inner.Actual = Right_Speed;
			
			PID_update(&Right_Inner);

			Yaw_PID.Actual = Yaw;
			PID_update(&Yaw_PID);
			
			Car(Left_Inner.Out, Right_Inner.Out);
//			Car(Left_Inner.Out, 0);
//			Car(1000, 1000);
			c1 = 0;
		}
		
		if(c2 >= 8)
		{
			if(turn_flag == 1)
			{
				Left_Outer.Actual = Left_Location;
				PID_update(&Left_Outer);
				
				Right_Outer.Actual = Right_Location;
				PID_update(&Right_Outer);
			}
			
			Left_Inner.Target = Left_Outer.Out - Yaw_PID.Out;
			Right_Inner.Target = Right_Outer.Out + Yaw_PID.Out;
			
			c2 = 0;
		}
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
