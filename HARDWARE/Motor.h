#ifndef __Motor_h
#define __Motor_h
#include "stm32f4xx.h"                  // Device header

void Timer_MotorInit(void);
void Set_Motor1(uint16_t Value);
void Set_Motor2(uint16_t Value);
void Set_Motor3(uint16_t Value);
void Set_Motor4(uint16_t Value);
void Set_MotorSpeed(int16_t Value1,int16_t Value2,int16_t Value3,int16_t Value4);
void Motor_Turn(char Mode);
#endif
