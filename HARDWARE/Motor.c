#include "stm32f4xx.h"                  // Device header

#define Motor1_1(x) GPIO_WriteBit(GPIOF,GPIO_Pin_0,(BitAction)(x));
#define Motor1_2(x) GPIO_WriteBit(GPIOF,GPIO_Pin_1,(BitAction)(x));
#define Motor2_1(x) GPIO_WriteBit(GPIOF,GPIO_Pin_2,(BitAction)(x));
#define Motor2_2(x) GPIO_WriteBit(GPIOF,GPIO_Pin_3,(BitAction)(x));
#define Motor3_1(x) GPIO_WriteBit(GPIOF,GPIO_Pin_4,(BitAction)(x));
#define Motor3_2(x) GPIO_WriteBit(GPIOF,GPIO_Pin_5,(BitAction)(x));
#define Motor4_1(x) GPIO_WriteBit(GPIOF,GPIO_Pin_6,(BitAction)(x));
#define Motor4_2(x) GPIO_WriteBit(GPIOF,GPIO_Pin_7,(BitAction)(x));

void Timer_MotorInit()
{
GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitstructure;
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_BDTRInitTypeDef TIM_BDTRInitStructure;
	
	// 使能时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	 RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);//使能GPIOF时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM8, ENABLE);
	
	// 配置引脚复用
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_TIM8);  // TIM8_CH1
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource7, GPIO_AF_TIM8);  // TIM8_CH2
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource8, GPIO_AF_TIM8);  // TIM8_CH3
	GPIO_PinAFConfig(GPIOC, GPIO_PinSource9, GPIO_AF_TIM8);  // TIM8_CH4
	
	// 配置GPIO
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;  // 无上下拉，避免干扰PWM信号
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	// 配置驱动GPIO
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_Init(GPIOF, &GPIO_InitStructure);


	// 配置时基
	TIM_TimeBaseInitstructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitstructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitstructure.TIM_Period = 1000 - 1;  // PWM周期 = 1000 * (84/84MHz) = 1000us = 1ms
	TIM_TimeBaseInitstructure.TIM_Prescaler = 84 - 1;  // 84MHz / 84 = 1MHz
	TIM_TimeBaseInitstructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM8, &TIM_TimeBaseInitstructure);
	
	// 配置BDTR寄存器 - 高级定时器特有
	TIM_BDTRStructInit(&TIM_BDTRInitStructure);
	TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Enable;
	TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Enable;
	TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_OFF;
	TIM_BDTRInitStructure.TIM_DeadTime = 0;
	TIM_BDTRInitStructure.TIM_Break = TIM_Break_Disable;
	TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_Low;
	TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Enable;
	TIM_BDTRConfig(TIM8, &TIM_BDTRInitStructure);
	
	// 配置PWM模式
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse =0;  
	TIM_OC1Init(TIM8, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(TIM8, TIM_OCPreload_Enable);
	

	TIM_OC2Init(TIM8, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(TIM8, TIM_OCPreload_Enable);

	

	TIM_OC3Init(TIM8, &TIM_OCInitStructure);
	TIM_OC3PreloadConfig(TIM8, TIM_OCPreload_Enable);


	TIM_OC4Init(TIM8, &TIM_OCInitStructure);
	TIM_OC4PreloadConfig(TIM8, TIM_OCPreload_Enable);

	TIM_CtrlPWMOutputs(TIM8, ENABLE);  // 高级定时器必须使能这个才能输出PWM
	// 使能预装载和PWM输出
	TIM_ARRPreloadConfig(TIM8, ENABLE);
	// 启动定时器
	TIM_Cmd(TIM8, ENABLE);
	
}

void Set_Motor1(uint16_t Value)
{
		if(Value <= 1000)
		TIM_SetCompare1(TIM8, Value);
}

void Set_Motor2(uint16_t Value)
{
	if(Value <= 1000)
		TIM_SetCompare2(TIM8, Value);
}

void Set_Motor3(uint16_t Value)
{
	if(Value <= 1000)
		TIM_SetCompare3(TIM8, Value);
}

void Set_Motor4(uint16_t Value)
{
	if(Value <= 1000)
		TIM_SetCompare4(TIM8, Value);
}

void Set_MotorSpeed(int16_t Value1,int16_t Value2,int16_t Value3,int16_t Value4)
{
	// 电机1
    if(Value1 > 0) {
        Motor1_1(1); Motor1_2(0); 
        Set_Motor1(Value1);
    } else {
        Motor1_1(0); Motor1_2(1); 
        Set_Motor1(-Value1);
    }
    
    // 电机2 - 修正为Set_Motor2
    if(Value2 > 0) {
        Motor2_1(0); Motor2_2(1); 
        Set_Motor2(Value2);  // 修正这里
    } else {
        Motor2_1(1); Motor2_2(0); 
        Set_Motor2(-Value2); // 修正这里
    }
    
    // 电机3 - 修正为Set_Motor3
    if(Value3 > 0) {
        Motor3_1(0); Motor3_2(1); 
        Set_Motor3(Value3);  // 修正这里
    } else {
        Motor3_1(1); Motor3_2(0); 
        Set_Motor3(-Value3); // 修正这里
    }
    
    // 电机4 - 修正为Set_Motor4
    if(Value4 > 0) {
        Motor4_1(1); Motor4_2(0); 
        Set_Motor4(Value4);  // 修正这里
    } else {
        Motor4_1(0); Motor4_2(1); 
        Set_Motor4(-Value4); // 修正这里
    }
}

void Motor_Turn(char Mode)
{
	switch(Mode)
	{
		case 1:	Set_MotorSpeed(450,450,-400,-400);break;//左转
		case 2:	Set_MotorSpeed(-400,-400,450,450);break;//右转
		case 3:break;//什么都不执行
		case 4:Set_MotorSpeed(800,800,800,800);break;//前进
		case 5:Set_MotorSpeed(900,900,50,50);break;//左转圈
		case 6:Set_MotorSpeed(50,50,900,900);break;//右转圈
		default :Set_MotorSpeed(0,0,0,0);//停止
	}
}
