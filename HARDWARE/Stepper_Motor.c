#include "stm32f4xx.h"                  // Device header
#include "JiangXie_Delay.h"

/*******************
步进电机

ST1---PC0   ST2---PC3//电平驱动
DIR1--PC1   DIR2--PC4//正反转
EN1---PC2   EN2---PC5//使能
*******************/

#define STP1(x)	GPIO_WriteBit(GPIOC,GPIO_Pin_0,(BitAction)(x));
#define STP2(x)	GPIO_WriteBit(GPIOC,GPIO_Pin_3,(BitAction)(x));
#define DIR1(x)	GPIO_WriteBit(GPIOC,GPIO_Pin_1,(BitAction)(x));
#define DIR2(x)	GPIO_WriteBit(GPIOC,GPIO_Pin_4,(BitAction)(x));
#define EN1(x)	GPIO_WriteBit(GPIOC,GPIO_Pin_2,(BitAction)(x));
#define EN2(x)	GPIO_WriteBit(GPIOC,GPIO_Pin_5,(BitAction)(x));


void Stepper_Init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_InitStructure.GPIO_PuPd=GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_100MHz;
	GPIO_Init(GPIOC,&GPIO_InitStructure);
}

void Set_StepperStart(char Stepper,char Start)//使能2个步进
{
	switch(Stepper)
	{
		case 1:EN1(Start);break;
		case 2:EN2(Start);break;
	}
}

void Set_StepperTurn(char Stepper,char Turn)//设置2个步进正反转
{
	switch(Stepper)
	{
		case 1:DIR1(Turn);break;
		case 2:DIR2(Turn);break;
	}
}

void Set_StepperValue(char Stepper,uint16_t Value,uint16_t Delay)//设置2个电机脉冲
{
	switch(Stepper)
	{
		case 1:for(;Value>0;Value--){STP1(1);Delay_us(Delay);STP1(0);Delay_us(Delay);};break;
		case 2:for(;Value>0;Value--){STP2(1);Delay_us(Delay);STP2(0);Delay_us(Delay);};break;
	}
}

