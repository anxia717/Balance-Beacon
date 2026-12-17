#include "SelfBuild_Electron_Calcu.h"
#include "headfile.h"

#define DIR_left  0
#define DIR_right 1

 
	   
struct AD_Data_Typedef  AD_Data;

uint8 ADC_DataGet(void)	
{
	uint16 ad_temp[5][5]={0};
		uint16 LL,L,M,R,RR,X,Y,Z;
	for(int8 i=0;i<5;i++)	//取五次电感值
	{
		ad_temp[0][i]=adc_convert(ADC_2,AD_CH_R__);
		ad_temp[1][i]=adc_convert(ADC_2,AD_CH_R_1);
		ad_temp[2][i]=adc_convert(ADC_2,AD_CH_M_1);
		ad_temp[3][i]=adc_convert(ADC_2,AD_CH_L_1);
		ad_temp[4][i]=adc_convert(ADC_2,AD_CH_L__);
	}
	for(int8 i=0;i<5;i++)//冒泡排序升序五次电感值
	{
		for(int8 j=0;j<4;j++)
		{
			for(int8 k=0;k<4-j;k++)
			{
				if(ad_temp[i][k] > ad_temp[i][k+1])        //前面的比后面的大  则进行交换
				{
					uint16 temp;
					temp = ad_temp[i][k+1];
					ad_temp[i][k+1] = ad_temp[i][k];
					ad_temp[i][k] = temp;
				}
			}
		}
	}
	//电感值归一化，排序后中间三个值得平均值作为当前电感值
    AD_Data.AD_R_R = (uint8)range_protect(100-(100*(((ad_temp[0][1] + ad_temp[0][2] + ad_temp[0][3]) / 3.0-ADC_R_R_Min)/ ((ADC_Max-ADC_R_R_Min)*1.0))),0,190);
	  AD_Data.AD_R   = (uint8)range_protect(100-(100*(((ad_temp[1][1] + ad_temp[1][2] + ad_temp[1][3]) / 3.0-ADC_R_Min)  / ((ADC_Max-ADC_R_Min)  *1.0))),0,190);
    AD_Data.AD_M   = (uint8)range_protect(100-(100*(((ad_temp[2][1] + ad_temp[2][2] + ad_temp[2][3]) / 3.0-ADC_M_Min)  / ((ADC_Max-ADC_M_Min)  *1.0))),0,190);
    AD_Data.AD_L   = (uint8)range_protect(100-(100*(((ad_temp[3][1] + ad_temp[3][2] + ad_temp[3][3]) / 3.0-ADC_L_Min)  / ((ADC_Max-ADC_L_Min)  *1.0))),0,190);
    AD_Data.AD_L_L = (uint8)range_protect(100-(100*(((ad_temp[4][1] + ad_temp[4][2] + ad_temp[4][3]) / 3.0-ADC_L_L_Min)/ ((ADC_Max-ADC_L_L_Min)*1.0))),0,190);
    return SUCCESS;
}

uint8 ADC_LastDataSave(void)	//保存上次AD值函数
{
    AD_Data.AD_L_Last   =  AD_Data.AD_L;
    AD_Data.AD_R_Last   =  AD_Data.AD_R;
    AD_Data.AD_L_L_Last =  AD_Data.AD_L_L;
    AD_Data.AD_R_R_Last =  AD_Data.AD_R_R;
    AD_Data.AD_M_Last   =  AD_Data.AD_M;
    return SUCCESS;	
}

float fHuandaoErrorOut = 0;
float GYROZ_SUM=0,SUM_LAST=0;
float SC_GYROZ_SUM=0,SC_SUM_LAST=0;
float gyroz_sum_K=5.2,XZCL=0,YZCL;
int huandao_direct;
int8 Flag_Huandao_DIR=1;
int8 Flag_Huandao_num;
int Flag_Sancha_DIR=-1;
float g_fHuandaoTurn =6;
float UI_Data[8] = {0};
int16 g_nHuandaoAnger = 300;
int Flag_Sancha=0;
float sancha_distance=0;
int8 Flag_Huandao=0;
float ADC_Calcu(void)	//电感算法
{
	 static int huandao_timer=0;

	 static float chabihe=0,CHA=0;
	 static float g_fDirectionError=0,fSanchaErrorOut =0,fHuandaoErrorOut_last=0;
	 static int Huandao_Timer=0;
	 static int16	 Huandao_Rise=0;				//中间树电感下降沿计数
   static int16 ADC_Prodata_M_1[3] = {0};
 	 static int8 Huandao_time;
   static int Huandao_time_1=0;
   static int Sancha_time=0;
   static int Sancha_time_1=0;
	 static int16	 Sancha_Rise=0;
   static int16 ADC_Prodata_M_2[3] = {0},ADC_Prodata_R_2[3] = {0},ADC_Prodata_L_2[3] = {0};	 
   static int Sancha_Dir=0;
	 static int Huandao_sum=0;
	 static int wupanflag=0;
	 static int Flag_DOWM=0;
 	 ADC_Prodata_M_2[2]=ADC_Prodata_M_2[1];ADC_Prodata_M_2[1]=ADC_Prodata_M_2[0];ADC_Prodata_M_2[0]=(int)(AD_Data.AD_M);
	 ADC_Prodata_L_2[2]=ADC_Prodata_L_2[1];ADC_Prodata_L_2[1]=ADC_Prodata_L_2[0];ADC_Prodata_L_2[0]=(int)(AD_Data.AD_L);
	 ADC_Prodata_R_2[2]=ADC_Prodata_R_2[1];ADC_Prodata_R_2[1]=ADC_Prodata_R_2[0];ADC_Prodata_R_2[0]=(int)(AD_Data.AD_R);
		ADC_DataGet();	//电感数据读取并滤波;
   Flag_Huandao_num=Flag_Huandao;
	 if(AD_Data.AD_M>70)	//锁差
	 {
		CHA = AD_Data.AD_R_R - AD_Data.AD_L_L;         
	 }
	chabihe =100 * (float)(CHA) / (float)(AD_Data.AD_L_L + AD_Data.AD_R_R+AD_Data.AD_M);	 
//	if(AD_Data.AD_M>110&&((AD_Data.AD_R_R> 150&& AD_Data.AD_L_L>100) || (AD_Data.AD_L_L >150&& AD_Data.AD_R_R>100) )&&Flag_Huandao==0)	
//	 {
//		Flag_Huandao =1; 
//			huandao_timer++;
//			GYROZ_SUM=0;
//		  SUM_LAST=0;
////		if((AD_Data.AD_R_R> 75&& AD_Data.AD_L_L>50)&&huandao_timer<=1) 
////			Flag_Huandao_DIR=DIR_left;
////		else if (AD_Data.AD_L_L >75&& AD_Data.AD_R_R>50&&huandao_timer<=1) 
////			Flag_Huandao_DIR=DIR_left; 		
//	}	
//	if(Flag_Huandao == 3 || Flag_Huandao == 5 )		//若进入环岛，开始记录旋转角度
//	{
//		SUM_LAST=GYROZ_SUM;
//		GYROZ_SUM += (gyroz *0.935f * 0.01f * gyroz_sum_K*0.24f);
//		
//	  Huandao_Timer++;
//	}
	if(Flag_Huandao == 1)
	 {
//     Huandao_time_1++;
//		 if(Huandao_time_1>200)
//			 Flag_Huandao=9;
		if(Huandao_Rise == 0 &&(((int)(AD_Data.AD_M ) > ADC_Prodata_M_1[0] && ADC_Prodata_M_1[0] > ADC_Prodata_M_1[1] && ADC_Prodata_M_1[1] > ADC_Prodata_M_1[2])))
		{
			Huandao_Rise = 3;
		}
		if(Huandao_Rise == 3 && (int)(AD_Data.AD_M) < ADC_Prodata_M_1[0]&& ADC_Prodata_M_1[0] < ADC_Prodata_M_1[1] && ADC_Prodata_M_1[1] < ADC_Prodata_M_1[2] && (int)(AD_Data.AD_M) > 120)//2
		{
			Flag_Huandao = 3;
//			if(AD_Data.AD_M<120)
//				Flag_Huandao = 9;
			ADC_Prodata_M_1[0] = 0, ADC_Prodata_M_1[1] = 0, ADC_Prodata_M_1[2] = 0;
//			Huandao_time_1=0;
		}
		ADC_Prodata_M_1[2] = ADC_Prodata_M_1[1], ADC_Prodata_M_1[1] = ADC_Prodata_M_1[0], ADC_Prodata_M_1[0] = (int)(AD_Data.AD_M);
	}
	if(Flag_Huandao == 3)
	{	
		gpio_set (Beep, 0);
//		fHuandaoErrorOut = g_fHuandaoTurn *  (float) ((AD_Data.AD_L_L-AD_Data.AD_R_R ) *0.5+ (AD_Data.AD_R - AD_Data.AD_L) * 4.5) / 5.0f;//竖直电感差比和;
//		if(fabs(GYROZ_SUM) > 30)
//		{
//			Flag_Huandao = 5;
//			gpio_set (Beep, 0);
//		}

//		if(fHuandaoErrorOut * Flag_Huandao_DIR<0) fHuandaoErrorOut =0 ;
//		if(fHuandaoErrorOut<50&&fHuandaoErrorOut>0)  fHuandaoErrorOut=50;
//		if(fHuandaoErrorOut>-50&&fHuandaoErrorOut<0)  fHuandaoErrorOut=-50;
//		if(fHuandaoErrorOut >200) fHuandaoErrorOut =200;
//		if(fHuandaoErrorOut < -200) fHuandaoErrorOut = -200;
////		if(fHuandaoErrorOut==0)  fHuandaoErrorOut=-
	}	
//	if(Flag_Huandao == 5 && fabs(GYROZ_SUM) > g_nHuandaoAnger)	//准备出环
//	{
//		Flag_Huandao = 7;
//		if(Flag_Huandao_DIR==1)
//		  Huandao_Timer = Huandao_Timer*0.2;
//		else
//			Huandao_Timer = Huandao_Timer*0.3;
//		 
//	}
//	if(Flag_Huandao == 7)
//	{
//		gpio_init(Beep, GPO, 1,GPO_PUSH_PULL);
//			if( Flag_Huandao_DIR==-1)
//			g_fDirectionError =  100 * ((float)(AD_Data.AD_M*1.1 -(AD_Data.AD_L_L*0.4+AD_Data.AD_L*0.5)) / (float)(AD_Data.AD_M+AD_Data.AD_L_L));
//			if( Flag_Huandao_DIR==1)
//			g_fDirectionError =  100 * ((float)((AD_Data.AD_R_R*0.5+AD_Data.AD_R*0.35)-AD_Data.AD_M*1) / (float)(AD_Data.AD_M+AD_Data.AD_R_R));
//			if(Flag_Huandao_DIR*g_fDirectionError>40)
//				g_fDirectionError=40*Flag_Huandao_DIR;
//		if(Huandao_Timer--< 0)
//		{	
//      gpio_init(Beep, GPO, 0,GPO_PUSH_PULL);              //蜂鸣器			
//			Flag_Huandao = 9;
//			Huandao_Rise = 0;
//			GYROZ_SUM = 0;
//      SUM_LAST=0;			
//		}
//	}
//	if(Flag_Huandao == 9 &&AD_Data.AD_R < 30&&  AD_Data.AD_L < 30)//判断是否出环，清零环岛标志位以便下次判断	
//	{
//		gpio_set (Beep, 0);
//   	Flag_Huandao = 10;
//		Flag_Huandao_DIR=-Flag_Huandao_DIR;
//		Huandao_Timer =0;
//		huandao_timer=0;
//	}
    return chabihe ;
}