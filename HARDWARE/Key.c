#include "stm32f4xx.h"                  // Device header
#include "LED.H"
#include "JiangXie_Delay.h"
#include "Key.h"

#define Key_Delay 0

void Key_Init(void)
{

	GPIO_InitTypeDef  GPIO_InitStructure;
//	NVIC_InitTypeDef   NVIC_InitStructure;
//	EXTI_InitTypeDef   EXTI_InitStructure;
	
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG, ENABLE);//使能GPIOG
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11; //KEY0 对应引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;//普通输入模式
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_Init(GPIOG, &GPIO_InitStructure);//初始化GPIOG

//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);//使能SYSCFG时钟
//	
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource6);//PE3连接到中断线3
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource7);//PE3连接到中断线3
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource8);//PE3连接到中断线3
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource9);//PE3连接到中断线3
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource10);//PE3连接到中断线3
//	SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOG, EXTI_PinSource11);//PE3连接到中断线3


//	/* 配置EXTI_Line0 */
//	EXTI_InitStructure.EXTI_Line = EXTI_Line6;//LINE0
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//使能LINE0
//	EXTI_Init(&EXTI_InitStructure);//配置
//	
//	EXTI_InitStructure.EXTI_Line = EXTI_Line7;//LINE0
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//使能LINE0
//	EXTI_Init(&EXTI_InitStructure);//配置
//	
//	EXTI_InitStructure.EXTI_Line = EXTI_Line8;//LINE0
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; 
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//使能LINE0
//	EXTI_Init(&EXTI_InitStructure);//配置
//	/* 配置EXTI_Line4 */
//	EXTI_InitStructure.EXTI_Line = EXTI_Line9;
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; 
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//中断线使能
//	EXTI_Init(&EXTI_InitStructure);//配置
//	
//		EXTI_InitStructure.EXTI_Line = EXTI_Line10;
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; 
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//中断线使能
//	EXTI_Init(&EXTI_InitStructure);//配置
//	
//		EXTI_InitStructure.EXTI_Line = EXTI_Line11;
//	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断事件
//	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; 
//	EXTI_InitStructure.EXTI_LineCmd = ENABLE;//中断线使能
//	EXTI_Init(&EXTI_InitStructure);//配置
//	
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;//外部中断
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x01;//抢占优先级0
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x02;//子优先级2
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能外部中断通道
//	NVIC_Init(&NVIC_InitStructure);//配置
//	
//	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;//外部中断
//	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0x02;//抢占优先级0
//	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0x02;//子优先级2
//	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;//使能外部中断通道
//	NVIC_Init(&NVIC_InitStructure);//配置
} 


//void EXTI9_5_IRQHandler(void)
//{
//    if (EXTI_GetITStatus(EXTI_Line6) == SET) 
//    {
//        Delay_ms(20); // 延时消抖
//        if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_6) == 0) // 再次确认按键状态
//        {
//            KeyNmber = 1;
//            // 等待按键释放
//            while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_6) == 0);
//            Delay_ms(20); // 释放消抖
//        }
//        EXTI_ClearITPendingBit(EXTI_Line6);
//    }
//    
//    if (EXTI_GetITStatus(EXTI_Line7) == SET) 
//    {
//        Delay_ms(20);
//        if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_7) == 0)
//        {
//            KeyNmber = 2;
//            while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_7) == 0);
//            Delay_ms(20);
//        }
//        EXTI_ClearITPendingBit(EXTI_Line7);
//    }
//    
//    if (EXTI_GetITStatus(EXTI_Line8) == SET) 
//    {
//        Delay_ms(20);
//        if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_8) == 0)
//        {
//            KeyNmber = 3;
//            while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_8) == 0);
//            Delay_ms(20);
//        }
//        EXTI_ClearITPendingBit(EXTI_Line8);
//    }
//    
//    if (EXTI_GetITStatus(EXTI_Line9) == SET) 
//    {
//        Delay_ms(20);
//        if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_9) == 0)
//        {
//            KeyNmber = 4;
//            while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_9) == 0);
//            Delay_ms(20);
//        }
//        EXTI_ClearITPendingBit(EXTI_Line9);
//    }
//}

//void EXTI15_10_IRQHandler(void)
//{
//    if (EXTI_GetITStatus(EXTI_Line10) == SET) 
//    {
//        Delay_ms(20);
//        if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_10) == 0)
//        {
//            KeyNmber = 5;
//            while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_10) == 0);
//            Delay_ms(20);
//        }
//        EXTI_ClearITPendingBit(EXTI_Line10);
//    }
//    
//    if (EXTI_GetITStatus(EXTI_Line11) == SET) 
//    {
//        Delay_ms(20);
//        if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11) == 0)
//        {
//            KeyNmber = 6;
//            while(GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11) == 0);
//            Delay_ms(20);
//        }
//        EXTI_ClearITPendingBit(EXTI_Line11);
//    }
//}

//void EXTI9_5_IRQHandler(void)
//{
//	if (EXTI_GetITStatus(EXTI_Line6) == SET) 
//		{
//			KeyNmber = 1;												//置键码为1
//      EXTI_ClearITPendingBit(EXTI_Line6); // 清除中断标志位
//    }
//		
//			if (EXTI_GetITStatus(EXTI_Line7) == SET) 
//		{
//      KeyNmber = 2;												//置键码为1
//       EXTI_ClearITPendingBit(EXTI_Line7); // 清除中断标志位
//    }
//		
//			if (EXTI_GetITStatus(EXTI_Line8) == SET) 
//		{
//			 KeyNmber = 3;	
//       EXTI_ClearITPendingBit(EXTI_Line8); // 清除中断标志位
//    }
//		
//			if (EXTI_GetITStatus(EXTI_Line9) == SET) 
//		{
//				 KeyNmber = 4;	
//       EXTI_ClearITPendingBit(EXTI_Line9); // 清除中断标志位
//    }
//}
//void EXTI15_10_IRQHandler(void)
//{
//		if (EXTI_GetITStatus(EXTI_Line10) == SET) 
//		{
//      	 KeyNmber = 5;	
//       EXTI_ClearITPendingBit(EXTI_Line10); // 清除中断标志位
//    }
//				if (EXTI_GetITStatus(EXTI_Line11) == SET) 
//		{
//      	 KeyNmber = 6;	
//       EXTI_ClearITPendingBit(EXTI_Line11); // 清除中断标志位
//    }
//}

uint8_t Key_GetNum(void)
{
    uint8_t KeyNum = 0;		//定义变量，默认键码值为0
	
	if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_6) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(Key_Delay);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_6) == 1);	//等待按键松手
		Delay_ms(Key_Delay);											//延时消抖
		KeyNum = 1;												//置键码为1
	}
	
	if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_7) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(Key_Delay);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_7) == 1);	//等待按键松手
		Delay_ms(Key_Delay);											//延时消抖
		KeyNum = 2;												//置键码为1
	}
	if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_8) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(Key_Delay);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_8) == 1);	//等待按键松手
		Delay_ms(Key_Delay);											//延时消抖
		KeyNum = 3;												//置键码为1
	}
	if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_9) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(Key_Delay);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_9) == 1);	//等待按键松手
		Delay_ms(Key_Delay);											//延时消抖
		KeyNum = 4;												//置键码为1
	}
	if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_10) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(Key_Delay);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_10) == 1);	//等待按键松手
		Delay_ms(Key_Delay);											//延时消抖
		KeyNum = 5;												//置键码为1
	}
	if (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11) == 0)			//读PB1输入寄存器的状态，如果为0，则代表按键1按下
	{
		Delay_ms(Key_Delay);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_11) == 1);	//等待按键松手
		Delay_ms(Key_Delay);											//延时消抖
		KeyNum = 6;												//置键码为1
	}
	
	return KeyNum;			//返回键码值，如果没有按键按下，所有if都不成立，则键码为默认值0
}
