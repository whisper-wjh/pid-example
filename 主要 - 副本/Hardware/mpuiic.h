#ifndef __MPUIIC_H_
#define __MPUIIC_H_
#include "stm32f10x.h"                  // Device header


void MPU_IIC_Delay(void);
void MPU_IIC_Init(void);
void MPU_IIC_Start(void);
void MPU_IIC_Stop(void);
void MPU_IIC_Send_Byte(uint8_t Byte);
uint8_t MPU_IIC_Read_Byte(uint8_t ack);
void MPU_IIC_Ack(void);
void MPU_IIC_NAck(void);
uint8_t MPU_IIC_Wait_Ack(void);


#endif 
