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
#include "Encoder.h"
#include "Motor.h"

#define EPSILON 0.0001

float Left_Target = 500, Left_Actual, Left_out;
float Left_Kp = 0.09, Left_Ki = 0.008, Left_Kd = 0;
float Left_Error0, Left_Error1, Left_ErrorInt;

float Right_Target = 500, Right_Actual, Right_out;
float Right_Kp = 0.09, Right_Ki = 0.008, Right_Kd = 0;
float Right_Error0, Right_Error1, Right_ErrorInt;

int main(void)
{
	Serial_Init();
	Encoder_Init();
	OLED_Init();
	Timer_Init();
	Motor_Init();
	
	while (1)
	{   	
		OLED_ShowSignedNum(1, 1, Left_Actual, 4);
		OLED_ShowSignedNum(2, 1, Right_Actual, 4);
//		OLED_ShowSignedNum(3, 1, locad, 4);
//		Motor_SetLeftSpeed(Left_out);
//		Motor_SetRightSpeed(Right_out);
//		Serial_Printf("%f, %f, %f\r\n", Left_Target, Left_Actual, Left_out);
		Serial_Printf("%f, %f, %f\r\n", Right_Target, Right_Actual, Right_out);
	}
}

void TIM3_IRQHandler(void)
{
	static uint16_t c;
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
	{
		c ++;
		if(c >= 4)
		{
			Left_Actual += Encoder1_Get();
			
			Left_Error1 = Left_Error0;
			Left_Error0 = Left_Target - Left_Actual;
			
			if(fabs(Left_Error0) < 15)
			{
				Left_ErrorInt += Left_Error0;
			}
			else
			{
				Left_ErrorInt = 0;
			}
			
			if(Left_ErrorInt > 5000)
			{
				Left_ErrorInt = 5000;
			}
			
			if(Left_ErrorInt < -5000)
			{
				Left_ErrorInt = -5000;
			}
			
			Left_out = Left_Kp * Left_Error0 + Left_Ki * Left_ErrorInt + Left_Kd * Left_Error1;
			
			if(Left_out > 100)
			{
				Left_out = 100;
			}
			
			if(Left_out < -100)
			{
				Left_out = -100;
			}
			
			Motor_SetLeftSpeed(Left_out);

			Right_Actual += Encoder2_Get();
			
			Right_Error1 = Right_Error0;
			Right_Error0 = Right_Target - Right_Actual;
			
			if(fabs(Right_Error0) < 35)
			{
				Right_ErrorInt += Right_Error0;
			}
			else
			{
				Right_ErrorInt = 0;
			}
			
			if(Right_ErrorInt > 5000)
			{
				Right_ErrorInt = 5000;
			}
			
			if(Right_ErrorInt < -5000)
			{
				Right_ErrorInt = -5000;
			}
			
			Right_out = Right_Kp * Right_Error0 + Right_Ki * Right_ErrorInt + Right_Kd * Right_Error1;
			
			if(Right_out > 100)
			{
				Right_out = 100;
			}
			
			if(Right_out < -100)
			{
				Right_out = -100;
			}
			
			Motor_SetRightSpeed(Right_out);
			
//			b = Encoder2_Get();
//			locad += b;
			c = 0;
		}
		TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
	}
}
