#ifndef __STEPPER_MOTOR_H
#define __STEPPER_MOTOR_H

#include "stm32f4xx.h"                  // Device header

void Stepper_Init(void);
void Set_StepperStart(char Stepper,char Start);//使能2个步进
void Set_StepperTurn(char Stepper,char Turn);//设置2个步进正反转
void Set_StepperValue(char Stepper,uint16_t Value,uint16_t Delay);//设置2个电机脉冲

#endif
