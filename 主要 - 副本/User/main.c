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

//float Left_Target = 25, Left_Actual, Left_out;
//float Left_Kp = 4, Left_Ki = 0.1, Left_Kd = 0;
//float Left_Error0, Left_Error1, Left_ErrorInt;

//float Right_Target = 25, Right_Actual, Right_out;
//float Right_Kp = 3.6, Right_Ki = 0.07, Right_Kd = 0;
//float Right_Error0, Right_Error1, Right_ErrorInt;

float Left_Speed, Left_Location;
float Right_Speed, Right_Location;

PID_t Left_Inner = {
	.Kp = 1.2,
	.Ki = 0.8,
	.Kd = 0,
	.OutMax = 1000,
	.OutMin = -1000,
};

PID_t Left_Outer = {
	.Kp = 210,
	.Ki = 0,
	.Kd = 400,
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
	.Kp = 210,
	.Ki = 0,
	.Kd = 400,
	.OutMax = 200,
	.OutMin = -200,
};

PID_t Yaw_PID = {
	.Kp = 0.5,
	.Ki = 0,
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
	Left_Outer.Target = 20;
	Right_Outer.Target = 20;	
	Yaw_PID.Target = 0;
	while (1)
	{   	
		OLED_ShowSignedNum(1, 8, Left_Inner.Actual, 4);
		OLED_ShowSignedNum(2, 8, Right_Inner.Actual, 4);
		OLED_ShowFNum(1,1,Roll,5,1);
		OLED_ShowFNum(2,1,Pitch,5,1);
		OLED_ShowFNum(3,1,Yaw,5,1);
		Serial_Printf("%f, %f, %f\r\n", Left_Inner.Actual, Right_Inner.Actual, Yaw_PID.Out);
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
			Left_Location += Left_Speed / 1061;
			
			Left_Inner.Actual = Left_Speed;
			PID_update(&Left_Inner);

			
//			if(fabs(Left_Ki) > EPSILON)
//			{
//				Left_ErrorInt += Left_Error0;
//			}
//			else
//			{
//				Left_ErrorInt = 0;
//			}

			Right_Speed = Encoder2_Get();
			Right_Location += Right_Speed / 1061;
			
			Right_Inner.Actual = Right_Speed;
			
//			if(Right_Inner.ErrorInt >= 1200)
//			{
//				Right_Inner.ErrorInt = 1200;
//			}
//			if(Right_Inner.ErrorInt <= -1200)
//			{
//				Right_Inner.ErrorInt = -1200;
//			}
			
			PID_update(&Right_Inner);
			
//			if(fabs(Right_Ki) > EPSILON)
//			{
//				Right_ErrorInt += Right_Error0;
//			}
//			else
//			{
//				Right_ErrorInt = 0;
//			}

			Yaw_PID.Actual = Yaw;
			PID_update(&Yaw_PID);
			
			Car(Left_Inner.Out, Right_Inner.Out);
//			Car(1000, 1000);
			c1 = 0;
		}
		
		if(c2 >= 8)
		{
			Left_Outer.Actual = Left_Location;
			PID_update(&Left_Outer);
//			Left_Inner.Target = Left_Outer.Out;
			
			Right_Outer.Actual = Right_Location;
			PID_update(&Right_Outer);
			
			Left_Inner.Target = Left_Outer.Out - Yaw_PID.Out;
			Right_Inner.Target = Right_Outer.Out + Yaw_PID.Out;
			
			c2 = 0;
		}
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
