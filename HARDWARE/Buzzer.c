#include "stm32f4xx.h"                  // Device header
#include "Delay.h"

#define Buzzer(x) GPIO_WriteBit(GPIOB,GPIO_Pin_12,(BitAction)(x));

void Buzzer_Init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	

	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_12;
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_100MHz;
	GPIO_Init(GPIOB,&GPIO_InitStructure);
	Buzzer(1);
}
void Buzzer_Ctrl(char Value)
{
	Buzzer(Value);
}
