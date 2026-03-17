#ifndef __PID_Angle_h
#define __PID_Angle_h

typedef struct
{
	float P;
	float I;
	float D;
}PID_AnglePIDValue;

float PID_AngleValue(PID_AnglePIDValue *Angle,float Target,float Actual);

#endif
