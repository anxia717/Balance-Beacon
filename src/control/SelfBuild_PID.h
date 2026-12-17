#ifndef _SELFBUILD_PID_H
#define _SELFBUILD_PID_H

#include "headfile.h"
#define	PWM_MAX                         990
#define	PWM_MIN                         -990

typedef struct
{
  float P;
  float I;
  float D;
  int16 MAX;
  int16 MIN;
  float error[3];
  float Ad_value;
	float PID_Out;
	float SumError;//累计误差
	float now_d_val;
	float last_d_val;
}PID;

typedef struct
{
  float P;
  float I;
  float D;
  float error[3];
  float Ad_value;
	float PID_Out;
}PID1;

extern PID PWM_PID;
extern PID turn_inside_zhidao_PID;
extern PID turn_inside_xiaowandao_PID;
extern PID turn_inside_dawandao_PID;
extern PID turn_outside_PID;
extern PID turn_inside_PID;
extern PID turn_jiasu_PID;
extern PID turn_inside_yuanhuan_PID;
extern PID turn_inside_sanchalu_PID;
extern PID turn_inside_PID;
extern PID turn_inside_cheku_PID;
extern PID turn_dianci_PID;
extern PID turn_inside_PID;
extern PID turn_gaosu_PID;


extern PID turn_inside_hhh_PID;
extern PID turn_inside_hhh1_PID;

extern PID1 g_PID_Speed1;
extern PID1 g_PID_Speed2;

extern float dongtai_P;

extern PID turn_inside_jiaosudu_PID;
extern PID turn_inside_jiaodu_PID;
extern PID turn_inside_sudu_PID;



float PID_Incremental(PID* PID_Ptr, float speed_real, float speed_ask);//不一定要和我这样这么写，只是给你一个参考
float PID_Positional(PID* PID_Ptr, float speed_real, float speed_ask);
float PID_Positional1(PID* PID_Ptr, float speed_real, float speed_ask);
void PID_Parameter_Init(PID *sptr);
float PID_Incremental1(PID* PID_Ptr, float speed_real, float speed_ask);

#endif
