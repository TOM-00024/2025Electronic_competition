#ifndef __TIMER_H
#define __TIMER_H
#include "stm32f4xx.h"                  // Device header

void TIM2_int_Init(void);
void Timer_StepperInit(uint16_t ARR,uint16_t PRESCALER);
void TIM4_Int_Init(void);
#endif
