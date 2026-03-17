#include "stm32f4xx.h"                  // Device header
#include "PID_Angle.H"

float PID_AngleValue(PID_AnglePIDValue *Angle,float Target,float Actual)
{
  	static float I_Value = 0;         // 静态变量保持积分值
    static float Last_Error = 0;      // 静态变量保持上次误差
    float PID_Value,D_Term;
    float Error = Target - Actual;
    I_Value += Error;
    
    // 积分限幅防止饱和
    if(I_Value > 100) I_Value = 100;
    else if(I_Value < -100) I_Value = -100;
    
    // 计算微分项
    D_Term = Error - Last_Error;
    Last_Error = Error;
    
    // 计算PID输出
     PID_Value = Angle->P * Error + Angle->I * I_Value + Angle->D * D_Term;
    
    // 输出限幅
    if(PID_Value > 500) PID_Value = 500;
    else if(PID_Value < -500) PID_Value = -500;
    
    return PID_Value;
}
