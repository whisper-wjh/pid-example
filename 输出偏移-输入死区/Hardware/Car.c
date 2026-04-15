#include "stm32f10x.h"                  // Device header
#include "Motor.h"

void Car_Init(void)
{
	Motor_Init();
}

void Car(int16_t Left_Speed, int16_t Right_Speed)
{
	Motor_SetLeftSpeed(Left_Speed);
	Motor_SetRightSpeed(Right_Speed);
}
