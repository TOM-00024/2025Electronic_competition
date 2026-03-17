#ifndef __Angle_motor_h
#define __Angle_motor_h

#include "stm32f4xx.h"                  // Device header

void Timer_AngleMotorInit(void);
void Set_AngleMotor2(uint16_t Value);
void Set_AngleMotor3(uint16_t Value);
#endif
