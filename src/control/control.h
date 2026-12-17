#ifndef _CONTROL_H
#define _CONTROL_H

#include "headfile.h"

typedef struct 
{
	int32 pwm_left;
	int32 pwm_right;
	int16 speed_left_read;
	int16 speed_right_read;

}motor_type;


extern motor_type MOTOR;
extern  float pitch,yaw,roll;
extern float   gyrox,gyroy,gyroz;
  
void speed_get(void );
void PWM_OUT(void );
void DataRead(void);
void speed_get(void );
void Oledshow(void);
int8 BM_get(void);
//void SpeedControl(void);
void SpeedPID1(uint8 times, float speed_ask);
void SpeedPID2(uint8 times, float speed_ask);
//void speed_sign(void );
int32 range_protect(int32 duty, int32 min, int32 max);
void zhuanxiang();
extern uint8 LastCenter;
#endif
