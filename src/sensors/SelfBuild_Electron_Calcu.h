#ifndef __SELFBUILD_ELECTRON_CALCU_H_
#define __SELFBUILD_ELECTRON_CALCU_H_

#include "headfile.h"

#define ADC_Max 3103//五电感最大值
#define ADC_R_R_Min ADC_R_R_Min_8bit*(ADC_Max/193)	//五电感最小值
#define ADC_R_Min   ADC_R_Min_8bit*(ADC_Max/193)
#define ADC_M_Min   ADC_M_Min_8bit*(ADC_Max/193)
#define ADC_L_Min   ADC_L_Min_8bit*(ADC_Max/193)
#define ADC_L_L_Min ADC_L_L_Min_8bit*(ADC_Max/193)

extern struct AD_Data_Typedef    AD_Data;
extern int8 Flag_Huandao;
extern int Flag_Sancha_DIR;
extern float SC_GYROZ_SUM,SC_SUM_LAST;
extern float GYROZ_SUM;
extern float gyroz_sum_K,X,Y;
extern int16 g_nHuandaoAnger;
extern float fHuandaoErrorOut;
extern int8 Flag_Huandao_DIR,Flag_Huandao_num;
extern int16 Huandao_DIR[3];
extern double Hengduan_angle;
extern int  huandao_flag, Flag_Sancha;
typedef enum
{
  L__ = 0,
  L_1,
  M_1,
  R_1,
  R__,
  ADC_NUM,
}ADC_POSITION;

struct AD_Data_Typedef	//电磁传感器数据相关结构体
{
	uint8 AD_L_L;	//最左侧电感值
	uint8 AD_L_L_Last;	//最左侧电感值上一次
	
	uint8 AD_L;	//左侧电感值
	uint8 AD_L_Last;	//左侧电感值上一次
	
	uint8 AD_M;	//中间电感值
	uint8 AD_M_Last;	//中间电感值上一次
	
	uint8 AD_R;	//右侧电感值
	uint8 AD_R_Last;	//右侧电感值上一次
	
	uint8 AD_R_R;	//最右侧电感值
	uint8 AD_R_R_Last;	//最右侧电感值上一次
};

float  ADC_Calcu(void);
uint8 ADC_DataGet(void);

#endif

