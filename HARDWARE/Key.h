#ifndef __KEY_H
#define __KEY_H
#include "stm32f4xx.h"                  // Device header

//extern uint8_t KeyNmber;

void Key_Init(void);
uint8_t Key_GetNum(void);

#endif
