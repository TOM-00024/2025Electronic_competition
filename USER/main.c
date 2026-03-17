#include "stm32f4xx.h"                  // Device header
#include "sys.h"
#include "usart.h"
#include "BUZZER.H"
#include "TIMER.H"
#include "STEPPER_MOTOR.H"
#include "JiangXie_Delay.h"
#include "OLED096.H"
#include "AD.H"
#include "LCD.H"
#include "delay.h"
#include "LED.H"
#include "Motor.h"
#include "JY61P.H"
#include "USART2.H"
#include "stdio.h"
#include "math.h"

#include "GPIO_EXTI.H"
#include "stp_23.h"
#include "PID_Angle.h"
#include "KEY.H"
/*******************
步进电机

ST1---PC0   ST2---PC3//电平驱动
DIR1--PC1   DIR2--PC4//正反转
EN1---PC2   EN2---PC5//使能

0.96OLED

SDA--PB11
SCL--PB10

蜂鸣器

IO--PB12

舵机

转向--PA1
夹子--PA2

按键（从左往右）

KEY1--PG6
KEY2--PG7
KEY3--PG8
KEY4--PG9
KEY5--PG10
Key_Start--PG11

LED显示状态
LED1--PB0
LED2--PB1
LED3--PB2
LED4--PB3
LED5--PB4


循迹模块

1--                                                                                                             V 
2--
3--
4--
5--
6--
7--
8--

LCD屏幕

背光--PB15
AFOUT--PD0,1,4,5,8,9,10,14,15和PE7~15
FSMC_A6--PF12
FSMC_A6--PG12
********************/
/********************
MG310电机

PWMA--PC6
AIN1--PF0
AIN2--PF1

PWMB--PC7
BIN1--PF2
BIN2--PF3

PWMC--PC8
CIN1--PF4
CIN2--PF5

PWMD--PC9
DIN1--PF6
DIN2--PF7
********************/
/********************
JY61P

RX--PA2
TX--PA3
********************/

#define ACC_UPDATE		0x01
#define GYRO_UPDATE		0x02
#define ANGLE_UPDATE	0x04
#define MAG_UPDATE		0x08
#define READ_UPDATE		0x80
static volatile char s_cDataUpdate = 0, s_cCmd = 0xff;
const uint32_t c_uiBaud[10] = {0, 4800, 9600, 19200, 38400, 57600, 115200, 230400, 460800, 921600};
static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum);
static void Delayms(uint16_t ucMs);
float fAcc[3], fGyro[3], fAngle[3],Angle[3]; //定义float数组为下面计算输出做准备
int i;
extern uint16_t Encoder_A,Encoder_D;//编码器
u16 receive_cnt;//计算成功接收数据帧次数
u16 distance;
uint16_t STP23_Value=0; 

float PID_JY61PAngleValue;
PID_AnglePIDValue Set_AnglePIDValue;

static char PID_Flag=1;
int Turn_State=0;        // 转向状态：0-直行 1-左转中 2-右转中 3-前进10cm中
float PID_Target = 0;      // PID目标角度
unsigned long advance_start_time = 0;  // 前进开始时间
int advance_complete = 0;  // 前进完成标志
uint16_t Question1_Delay=0;
int turn_sequence = 0;          // 转弯序列计数器
int base_speed = 0;           // 基础速度

static int Mode=0;//模式切换
uint8_t KeyNmber;//按键识别
uint8_t Mode_Start=0;


void LCD_DisPlay()
{
	LCD_ShowString(0,20,50,12,12,"Encoder_A:");
	LCD_ShowString(130,20,50,12,12,"Encoder_D:");
	LCD_ShowString(0,40,50,24,24,"PID1:");
	LCD_ShowString(0,80,50,24,24,"Car_juli:");
	LCD_ShowString(0,105,50,24,24,"STP23:");
	LCD_ShowString(0,130,50,24,24,"Angle:");
	LCD_ShowString(0,200,50,24,24,"MODE:");
	LCD_ShowString(0,260,200,24,24,"MODE_State:");
}

void LCD_DisPlayNumber()
{

	LCD_ShowNum(60,20,Encoder_A,5,12);
	LCD_ShowNum(190,20,Encoder_D,5,12);
//	LCD_ShowNum(130,40,PID_JY61PAngleValue,5,24);
	 LCD_ShowNum(130,105,STP23_Value,5,24);
  LCD_ShowSignedNum(130,130,fAngle[2],5,24);
  LCD_ShowSignedNum(130,200,Mode,1,24);
	 LCD_ShowSignedNum(150,260,Mode_Start,1,24);
}

void Question1()
{
	float Question1_PIDvALUE=0;
	
	
	  Question1_PIDvALUE = 1.3*PID_JY61PAngleValue;  // 实际应使用PID计算值
  
//        // 设置电机速度
        Set_MotorSpeed(
            base_speed + Question1_PIDvALUE,  // 左前
            base_speed + Question1_PIDvALUE,  // 左后
            base_speed - Question1_PIDvALUE,  // 右前
            base_speed - Question1_PIDvALUE   // 右后
        );
	
//	if (STP23_Value <= 0) {
//        Motor_Turn(0);  // 停车
//        return;
//    }

//  if (Turn_State == 0) {
//        
//        // 根据当前目标角度计算调整值
////        if (PID_Target == 90) adjust = (fAngle[2] - 90) * 2;
////        else if (PID_Target == -90) adjust = (fAngle[2] + 90) * 2;
//        Question1_PIDvALUE = PID_JY61PAngleValue;  // 实际应使用PID计算值
//        
//        // 设置电机速度
//        Set_MotorSpeed(
//            base_speed + Question1_PIDvALUE,  // 左前
//            base_speed + Question1_PIDvALUE,  // 左后
//            base_speed - Question1_PIDvALUE,  // 右前
//            base_speed - Question1_PIDvALUE   // 右后
//        );
//    }
//		
//		 if (Turn_State == 1) {
//		  	Motor_Turn(5);
//			 if(fAngle[2]<=70 && fAngle[2]>=50)
//			 {
//				 PID_Target=64;//目标值改为90
//				 PID_Flag=1;//开启PID
//				 Turn_State=0;//返回直行状态
//			 }
//		 }
//		 
//		 	 if (Turn_State == 2) {
//		  	Motor_Turn(6);
//			 if(fAngle[2]<=10 && fAngle[2]>=-10)
//			 {
//				 PID_Target=0;//目标值改为90
//				 PID_Flag=1;//开启PID
//				 Turn_State=0;//返回直行状态
//			 }
//		 }
//	  if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=15100&&(Encoder_A+Encoder_D)/2<15800)
//		{
//			Turn_State=1;//进入第一个转向
//		}
//			if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=19000&&(Encoder_A+Encoder_D)/2<19700)
//		{
//			Turn_State=2;//进入第一个转向
//		}
}


// 第二问主函数
void Question2() {
	   int Question2_PIDValue = 0;
    if (STP23_Value <= 700) {
        Motor_Turn(0);  // 停车
			base_speed=0;
			Question2_PIDValue=0;
    }
    // 直行状态的速度控制
    if (Turn_State == 0) {
        // 计算PID调整值（实际应使用PID计算值）

        
        // 根据当前目标角度计算调整值
//        if (PID_Target == 90) adjust = (fAngle[2] - 90) * 2;
//        else if (PID_Target == -90) adjust = (fAngle[2] + 90) * 2;
        Question2_PIDValue = PID_JY61PAngleValue;  // 实际应使用PID计算值
        
        // 设置电机速度
        Set_MotorSpeed(
            base_speed + Question2_PIDValue,  // 左前
            base_speed + Question2_PIDValue,  // 左后
            base_speed - Question2_PIDValue,  // 右前
            base_speed - Question2_PIDValue   // 右后
        );
    }
//		 if (Turn_State == 5) {
////        // 根据当前目标角度计算调整值
////        if (PID_Target == 90) adjust = (fAngle[2] - 90) * 2;
////        else if (PID_Target == -90) adjust = (fAngle[2] + 90) * 2;
//        adjust = PID_JY61PAngleValue;  // 实际应使用PID计算值
//        
//        // 设置电机速度
//        Set_MotorSpeed(
//            700 + adjust,  // 左前
//            700 + adjust,  // 左后
//            700 - adjust,  // 右前
//            700 - adjust   // 右后
//        );
//    }
		switch(Turn_State)
		{
			
			case 1:	PID_Flag=0;Motor_Turn(5);//左转
			 if(fAngle[2]>=50 && fAngle[2]<70)
			 {
				 PID_Target=55;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 };
			 break;
			case 2:	PID_Flag=0;Motor_Turn(6);//
			 if(fAngle[2]>-70 && fAngle[2]<-50)
			 {
				 PID_Target=-60;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
			 break;
			case 3:PID_Flag=0;	Motor_Turn(5);//
			 if(fAngle[2]>45 && fAngle[2]<60)
			 {
				 PID_Target=55;//目标值改为
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
			 break;
			case 4:	PID_Flag=0;Motor_Turn(6);//
			 if((fAngle[2]>-10 && fAngle[2]<10))
			 {
				 PID_Target=0;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直流状态
			 }
			 break;
		}
		if((Encoder_A+Encoder_D)/2>=3800 && (Encoder_A+Encoder_D)/2<5000)
		{
			Turn_State=1;//进入第一次左转向
		}
			if((Encoder_A+Encoder_D)/2>=7900 && (Encoder_A+Encoder_D)/2<11000)
		{
			Turn_State=2;//进入第一次右转向
		}
			if((Encoder_A+Encoder_D)/2>=12500 && (Encoder_A+Encoder_D)/2<13000)
		{
			Turn_State=3;//进入第二次左转向
		}
			if((Encoder_A+Encoder_D)/2>=18500 && (Encoder_A+Encoder_D)/2<19000)
		{
			Turn_State=4;//进入第二次右转向
		}
		
}

//转向状态：0-直行 1右旋转
void Question3()
{
	
	int Value=0,Quckly_Speed=0;
//	if (STP23_Value <= 0) {
//        Motor_Turn(0);  // 停车
//        return;
//    }
    // 状态机处理
	 // 直行状态的速度控制
    if (Turn_State == 0) {
        // 计算PID调整值（实际应使用PID计算值）
//        PID_Flag=0;//关闭PID
        // 根据当前目标角度计算调整值
         Value = PID_JY61PAngleValue;  // 实际应使用PID计算值
        if(Quckly_Speed==1&&fAngle[2]<4)
				{
        // 设置电机速度
        Set_MotorSpeed(
            750 + Value,  // 左前
            750 + Value,  // 左后
            750 - Value,  // 右前
            750 - Value   // 右后
				);
				}
				else{
										// 设置电机速度
					Set_MotorSpeed(
							650 + Value,  // 左前
							650 + Value,  // 左后
							650 - Value,  // 右前
							650 - Value   // 右后
					);
				}

    }
		
		 if (Turn_State == 1) {
			 PID_Flag=0;
		   Set_MotorSpeed(50,50,800,800);//右转圈
			 if(fAngle[2]<=110 && fAngle[2]>=5 && (Encoder_A+Encoder_D)/2>=10000)
			 {
				 PID_Target=90;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
		 }
			 
		 if (Turn_State == 2) {
		  	PID_Flag=0;
			 Set_MotorSpeed(50,50,800,800);//右转圈
			 if(fAngle[2]<=13 && fAngle[2]>-10 && (Encoder_A+Encoder_D)/2>=22500)
			 {
				 PID_Target=-5;//目标值改为0
				 PID_Flag=1;//开启PID
				 Quckly_Speed=1;//进入高速，等待判定
				 Turn_State=0;//返回快速状态
			 }
    } 
//		
//		 
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=8050&&(Encoder_A+Encoder_D)/2<9000)
		{
			Turn_State=1;//进入第一圈
		}
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=17500 &&(Encoder_A+Encoder_D)/2<20000)
		{
			Turn_State=2;//进入第二圈
		}
}
void Question4()
{
	 if (Turn_State == 0) {
        // 计算PID调整值（实际应使用PID计算值）
        int Question4_PIDValue = 0;
//        PID_Flag=0;//关闭PID
        // 根据当前目标角度计算调整值
//        if (PID_Target == 90) adjust = (fAngle[2] - 90) * 2;
//        else if (PID_Target == -90) adjust = (fAngle[2] + 90) * 2;
         Question4_PIDValue = PID_JY61PAngleValue;  // 实际应使用PID计算值
        
        // 设置电机速度
        Set_MotorSpeed(
            base_speed + Question4_PIDValue,  // 左前
            base_speed + Question4_PIDValue,  // 左后
            base_speed - Question4_PIDValue,  // 右前
            base_speed - Question4_PIDValue   // 右后
        );
    }
	 if(Turn_State==1)//左转
	 {
		 PID_Flag=0;
		Motor_Turn(5);
			 if(fAngle[2]<=100 && fAngle[2]>=80)
			 {
				 PID_Target=90;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 	 if(Turn_State==2)//右转
	 {
		   Motor_Turn(6);
			 if(fAngle[2]<=10 && fAngle[2]>=-10)
			 {
				 PID_Target=0;//目标值改为 0
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 	 	if(Turn_State==3)//右转斜着进路口
	 {
		  Motor_Turn(6);
			 if(fAngle[2]<=-50 && fAngle[2]>=-70)
			 {
				 PID_Target=-70;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 if(Turn_State==4)//左转出赛道
	 {
		   Motor_Turn(5);
			 if(fAngle[2]<=10 && fAngle[2]>-15)
			 {
				 PID_Target=0;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=3800&&(Encoder_A+Encoder_D)/2<6000)
		{
			Turn_State=1;//左转进入道路
		}
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=10800&&(Encoder_A+Encoder_D)/2<11000)
		{
			Turn_State=2;//右转进入道路
		}
			if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=17000&&(Encoder_A+Encoder_D)/2<17500)
		{
			Turn_State=3;//斜转进入道路
		}
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=19500&&(Encoder_A+Encoder_D)/2<21000)
		{
			Turn_State=4;//出路口
		}
		
}

void Question5()
{
	 if (Turn_State == 0) {
        // 计算PID调整值（实际应使用PID计算值）
        int Question5_PIDValue = 0;
//        PID_Flag=0;//关闭PID
        // 根据当前目标角度计算调整值
//        if (PID_Target == 90) adjust = (fAngle[2] - 90) * 2;
//        else if (PID_Target == -90) adjust = (fAngle[2] + 90) * 2;
         Question5_PIDValue = PID_JY61PAngleValue;  // 实际应使用PID计算值
        
        // 设置电机速度
        Set_MotorSpeed(
            base_speed + Question5_PIDValue,  // 左前
            base_speed + Question5_PIDValue,  // 左后
            base_speed - Question5_PIDValue,  // 右前
            base_speed - Question5_PIDValue   // 右后
        );
    }
	 if(Turn_State==1)//右转
	 {
		  PID_Flag=0;
		  Motor_Turn(6);
			 if(fAngle[2]>=-75 && fAngle[2]<=-50)
			 {
				 PID_Target=-68;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 	 if(Turn_State==2)//左转
	 {
		 	 PID_Flag=0;
		   Motor_Turn(5);
			 if(fAngle[2]<=5 && fAngle[2]>=-20)
			 {
				 PID_Target=0;//目标值改为 0
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 	 	if(Turn_State==3)//左转斜着进路口
	 {
		    PID_Flag=0;
		    Motor_Turn(5);
			 if(fAngle[2]<=55 && fAngle[2]>=35)
			 {
				 PID_Target=52;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 	 	 if(Turn_State==4)//右转回正
	 {
		  Motor_Turn(6);
			 if(fAngle[2]<=20 && fAngle[2]>=-10)
			 {
				 PID_Target=0;//目标值改为90
				 PID_Flag=1;//开启PID
				 Turn_State=0;//返回直行状态
			 }
	 }
	 
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=3800&&(Encoder_A+Encoder_D)/2<5000)
		{
			Turn_State=1;//右转进入道路
		}
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=6700&&(Encoder_A+Encoder_D)/2<7300)
		{
			Turn_State=2;//左转进入道路
		}
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=13000&&(Encoder_A+Encoder_D)/2<14000)
		{
			Turn_State=3;//左斜转进入道路
		}
		if(Turn_State==0&&(Encoder_A+Encoder_D)/2>=22500&&(Encoder_A+Encoder_D)/2<23000)
		{
			Turn_State=4;//左斜转进入道路
		}
		
}


void Question(char Mode)
{
	switch(Mode)
	{
		case 1:Question1();break;
		case 2:Question2();break;
		case 3:Question3();break;
		case 4:Question4();break;
		case 5:Question5();break;
	}
	
}

void Mode_Qiehuan()
{
	switch(KeyNmber)
	{
		case 1:
		GPIOB->ODR=0XFFFE;
		Mode=1;
		break;
		
		case 2:
		GPIOB->ODR=0XFFFD;
		Mode=2;
		break;
		
		case 3:
		GPIOB->ODR=0XFFFB;
		Mode=3;
		break;
		
		case 4:
		GPIOB->ODR=0XFFF7;
		Mode=4;
		break;
		
		case 5:
		GPIOB->ODR=0XFFEF;
		Mode=5;
		break;
		
		case 6:
		GPIOB->ODR=0XFFE0;
		Mode_Start=1 ;
		break;
	}
}

int main()
{
	delay_init(168);      //初始化延时函数
	uart_init(115200);//串口1初始化接PC端
	Usart2Init(115200);//串口2初始化接传感器端
	WitInit(WIT_PROTOCOL_NORMAL, 0x50);//初始化标准协议，设置设备地址
	WitRegisterCallBack(SensorDataUpdata);//注册获取传感器数据回调函数   串口2接收数据调用SensorDataUpdata函数
	WitDelayMsRegister(Delayms);//注册延时回调函数
	LED_Init();
	LCD_Init();           //初始化LCD FSMC接口
	Timer_MotorInit();//初始化电机
	TIM2_int_Init();
  TIM4_Int_Init();
	MotorEncoder_Init();//计数电机编码器
	stp23_Usart3Init(921600);
	GPIO_ResetBits(GPIOF,GPIO_Pin_9);
	POINT_COLOR=RED;      //画笔颜色：红色
	LCD_DisPlay();                                        
//	Key_Init();
	
	while (1)//循环语句
	{

		Mode_Qiehuan();//模式切换
		if(Mode_Start==1)
		{
			Question(Mode);
		}	
		 
		LCD_ShowNum(30,160,turn_sequence,1,24);

		LCD_DisPlayNumber();
//    Set_MotorSpeed(200+PID_JY61PAngleValue,200+PID_JY61PAngleValue,200-PID_JY61PAngleValue,200-PID_JY61PAngleValue);//走直线PID，陀螺仪角度为180到-180
		
//		printf("成功接收%d次\r\n",receive_cnt);
		printf("距离是%dcm\r\n",STP23_Value);
//		Delay_ms(20);
		printf("Encoder_A:%d,Encoder_D:%d\r\n",Encoder_A,Encoder_D);
//		printf("angle:%.3f %.3f %.3f\r\n", Angle[0], Angle[1], Angle[2]);
//		printf("PID=%f\r\n",PID_JY61PAngleValue);
		printf("Angle=%f\r\n",fAngle[2]);
	}
}

static void Delayms(uint16_t ucMs)//延时程序
{
	delay_ms(ucMs);
}

static void SensorDataUpdata(uint32_t uiReg, uint32_t uiRegNum)//传感器数据升级
{
	int i;
    for(i = 0; i < uiRegNum; i++)
    {
        switch(uiReg)//判断uiReg的数据是什么来进行选择对应的操作
        {
//            case AX:
//            case AY:
            case AZ:
				s_cDataUpdate |= ACC_UPDATE;//s_cDataUpdate变量和ACC_UPDATE变量或运算后的结果再把结果赋值给s_cDataUpdate，如s_cDataUpdate=s_cDataUpdate|和ACC_UPDATE
            break;
//            case GX:
//            case GY:
            case GZ:
				s_cDataUpdate |= GYRO_UPDATE;
            break;
//            case HX:
//            case HY:
            case HZ:
				s_cDataUpdate |= MAG_UPDATE;
            break;
//            case Roll:
//            case Pitch:
            case Yaw:
				s_cDataUpdate |= ANGLE_UPDATE;
            break;
            default:
				s_cDataUpdate |= READ_UPDATE;
			break;
        }
		uiReg++;
    }
}

volatile uint16_t JY61P_Delay=0;
void TIM2_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)
	{	
		/***********************************
		获取角度函数
		***********************************/
		Set_AnglePIDValue.P = 25.0f;   // 比例系数增大
    Set_AnglePIDValue.I = 0.2f;    // 加入积分项消除静差
    Set_AnglePIDValue.D = 2.0f;    // 微分系数调整
		
		 JY61P_Delay++;
		if(JY61P_Delay>20)
		{
			JY61P_Delay=0;
			if(s_cDataUpdate)//在注册获取传感器数据回调函数会对变量进行赋值
			{
				for(i = 0; i < 3; i++)//for循环待i不符合条件时跳出for循环
				{
					fAcc[i] = sReg[AX+i] / 32768.0f * 16.0f;//算法公式
					fGyro[i] = sReg[GX+i] / 32768.0f * 2000.0f;//算法公式
					fAngle[i] = sReg[Roll+i] / 32768.0f * 180.0f;//算法公式
//					Angle[i]=fmod(fAngle[i],360.0f)<0? fAngle[i]+360.0f:fAngle[i];
				}
				if(s_cDataUpdate & ANGLE_UPDATE)
				{
//					printf("angle:%.3f %.3f %.3f\r\n", Angle[0], Angle[1], Angle[2]);
					s_cDataUpdate &= ~ANGLE_UPDATE;
				}
			}
			PID_JY61PAngleValue=PID_Flag*PID_AngleValue(&Set_AnglePIDValue,PID_Target,fAngle[2]);
		}
		/***********************************/
		/***********************************/
		
		TIM_ClearITPendingBit(TIM2,TIM_IT_Update);
	}
}

uint8_t Delay_DisPlay=0;

 //定时器4中断服务函数
void TIM4_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM4,TIM_IT_Update)==SET) //溢出中断
	{

		STP23_Value=distance;//获取超声波距离，单位为mm
		if(advance_start_time)
		{
			Question1_Delay++;
		}
		if(advance_complete)
		{
			Question1_Delay=0;
		}
		KeyNmber=Key_GetNum();
//		if(STP23_Value<=20)//保护小车
//		{
//			Motor_Turn(0);
//		}
		
   TIM_ClearITPendingBit(TIM4,TIM_IT_Update);  //清除中断标志位
	}
}


