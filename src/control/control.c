#include "control.h"
#include "headfile.h"

/* Board-specific assignments are intentionally not published.
 * Define these PLATFORM_* symbols in your private board configuration.
 */

   motor_type MOTOR;
	 float  gyrox,gyroy,gyroz;
	 float pitch,yaw,roll;
	int16_t gyrox_temp=0,gyroy_temp=0,gyroz_temp=0;
	int chonga=-1;
///***************pwm输出函数****************/
void PWM_OUT(void ) 
{
	
//	if(flag_run == 1 && qipao_flag != 0)
//	{
				if(MOTOR.pwm_left>1000){
				MOTOR.pwm_left=999;
			}
			if(MOTOR.pwm_left<-1000){
				MOTOR.pwm_left=-999;
			}
			if(MOTOR.pwm_right>1000){
				MOTOR.pwm_right=999;
			}
			if(MOTOR.pwm_right<-1000){
				MOTOR.pwm_right=-999;
			}
			
			
			
			if(MOTOR.pwm_left <0)
			{ 
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_LEFT_REVERSE,-MOTOR.pwm_left);
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_LEFT_FORWARD,0);		
			}
			else 
			{
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_LEFT_REVERSE, 0);
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_LEFT_FORWARD, MOTOR.pwm_left);			
			}
			if(MOTOR.pwm_right <0)
			{
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_RIGHT_REVERSE,-MOTOR.pwm_right);
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_RIGHT_FORWARD,0);		
			}
			else 
			{
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_RIGHT_REVERSE,0);
				pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_RIGHT_FORWARD,MOTOR.pwm_right);			
			}
//	}
	
//	if(qipao_flag == 0)
//	{
//			pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_LEFT_REVERSE,0);
//			pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_LEFT_FORWARD,0);	
//			pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_RIGHT_REVERSE,0);
//			pwm_duty_updata (PLATFORM_MOTOR_PWM_TIMER,PLATFORM_PWM_CH_RIGHT_FORWARD,0);
//	}

	
}


/*************读取mpu6050数据函数*********/
/*************2ms/次 *********************/
void DataRead(void)//陀螺仪会读取数据失败
{
	static float RollReadOld = 0, PitchReadOld = 0, YawReadOld = 0;
	
	    gyroy_temp = 0;
	
// g_nBattery =(uint16 )(adc_get_once(AD_CH_BAT,ADC_12bit) / 4095.0 * 5.61* 3.3 * 100);
	
	if(MPU6050_DMPGetData(&pitch, &roll, &yaw))
	{
	   pitch = PitchReadOld;
//		 roll= RollReadOld;
//		 yaw = YawReadOld;
	}
	MPU6050_ReadData(MPU6050_GYRO_Y ,&gyroy_temp);
	MPU6050_ReadData(MPU6050_GYRO_Z ,&gyroz_temp);
	MPU6050_ReadData(MPU6050_GYRO_X ,&gyrox_temp);
    gyroy = (gyroy_temp) / 16.384 - 0.2259-0.3;
	  gyroz = (gyroz_temp) / 16.384 - 0.2259+1-0.4;
	  gyrox = (gyrox_temp) / 16.384 - 0.2259+3.4;
	  PitchReadOld = pitch;
	  RollReadOld = roll;
	  YawReadOld = yaw;
}


/*    **     获取编码器数据函数       **       */
void speed_get(void )
{
  if(gpio_get(PLATFORM_LEFT_ENCODER_DIR_PIN))
			MOTOR.speed_left_read=tim_encoder_get_count (PLATFORM_LEFT_ENCODER_TIMER);
	else
		 	MOTOR.speed_left_read=-tim_encoder_get_count (PLATFORM_LEFT_ENCODER_TIMER);
  if(gpio_get(PLATFORM_RIGHT_ENCODER_DIR_PIN))
			MOTOR.speed_right_read=-tim_encoder_get_count (PLATFORM_RIGHT_ENCODER_TIMER);
	else
		 	MOTOR.speed_right_read=tim_encoder_get_count (PLATFORM_RIGHT_ENCODER_TIMER);
}


//******** 限幅保护 *********//
int32 range_protect(int32 duty,int32 min,int32 max)//限幅保护
{
	if (duty >= max)
	{
		return max;
	}
	if (duty <= min)
	{
		return min;
	}
	else
	{
		return duty;
	}
}


//*************************拨码开关***************************//
 int8 BM_get(void)
{
	  int8 bm_value=0;
		if(gpio_get(PLATFORM_SWITCH_1_PIN) == 0 ) //1
     bm_value|=0x01;
		if(gpio_get(PLATFORM_SWITCH_2_PIN) == 0 ) //2
     bm_value|=0x02;	
	return bm_value;
}

void Oledshow(void)
{
	static int8 Last_BM_flag=0;
  int8 Button_flag,BM_flag;
	BM_flag=BM_get();
	
	if(Last_BM_flag!=BM_flag)
	{
		Last_BM_flag=BM_flag,OLED_ClearScreen(BLACK);//键值改变进行清屏
		Button_flag=0;
	}
	
  if(BM_flag&0x0f)	
	{
		if(BM_flag==0x01)	
		{ 
			oled_dis_bmp(ROW, COL, (uint8 *)CameraBinary,Threshold_Value);
		}	
   if(BM_flag==0x02)	
		{
			oled_printf_float(0,0,ruku_flag ,5,3);
//			oled_printf_float(0,1,baidianshu2,5,3);
//			oled_printf_float(0,2,youjinyuanhuan4,5,3);
//			oled_printf_float(0,3,youjinyuanhuan5,5,3);
//			oled_printf_float(0,4,youjinyuanhuan6,5,3);
//			oled_printf_float(0,5,youjinyuanhuan7,5,3);
//			oled_printf_float(0,6,youjinyuanhuan2,5,3);
//			oled_printf_float(0,7,Threshold_Value,5,3);

			
//			oled_int16(0,0,duan_hang );
//			oled_int16(0,1,L_Line[1]);
//			oled_int16(0,2,L_Line[2]);
//			oled_int16(0,3,L_Line[3]);
//			oled_int16(0,4,L_Line[4]);
//			oled_int16(0,5,L_Line[5]);
//			oled_int16(0,6,L_Line[6]);
//			oled_int16(0,7,L_Line[7]);
//		
//			oled_int16(40,0,L_Line[8]);
//			oled_int16(40,1,L_Line[9]);
//			oled_int16(40,2,L_Line[10]);
//			oled_int16(40,3,L_Line[11]);
//			oled_int16(40,4,L_Line[12]);
//			oled_int16(40,5,L_Line[13]);
//			oled_int16(40,6,L_Line[14]);
//			oled_int16(40,7,L_Line[15]);
//			
//			oled_int16(80,0,L_Line[16]);
//			oled_int16(80,1,L_Line[17]);
//			oled_int16(80,2,L_Line[18]);
//			oled_int16(80,3,L_Line[19]);
//			oled_int16(80,4,L_Line[20]);
//			oled_int16(80,5,L_Line[21]);
//			oled_int16(80,6,L_Line[22]);
//			oled_int16(80,7,L_Line[23]);
			
		}					
  }
	Last_BM_flag = BM_flag;
}


void SpeedPID1(uint8 times, float speed_ask)
{
	static float  fSpeedPIDOutOld = 0;
	float fSpeedError = 0;
	float error;
	int index = 1;
	int16 ILimt=10;//10
  if(times == SPEED_PERIOD)
  {
		fSpeedError = speed_ask - averagespeed;
				
		fSpeedError = (fSpeedError > 20 ? 20 : fSpeedError);
		
		error = fSpeedError > 0 ? fSpeedError : -fSpeedError;
		
		index = error > ILimt ? 0 : 1;
		
		fSpeedPIDOutOld = g_PID_Speed1.PID_Out;
		
		g_PID_Speed1.error[0] = fSpeedError;
		
		if(qipao_flag == 1 && Flag_time < 150  && chuku_flag == 2)
		{
			g_PID_Speed1.PID_Out += (g_PID_Speed1.P+8) * (g_PID_Speed1.error[0] - g_PID_Speed1.error[1]) + 
													 (g_PID_Speed1.I+0.2) * g_PID_Speed1.error[0];
		}
		else if(tingche == 1)
		{
				g_PID_Speed1.PID_Out += (g_PID_Speed1.P+30) * (g_PID_Speed1.error[0] - g_PID_Speed1.error[1]) + 
													 (g_PID_Speed1.I+10) * g_PID_Speed1.error[0];
		}
		else{
			g_PID_Speed1.PID_Out += g_PID_Speed1.P * (g_PID_Speed1.error[0] - g_PID_Speed1.error[1]) + 
												 g_PID_Speed1.I * g_PID_Speed1.error[0] * index;
		}
		
		g_PID_Speed1.error[1] = g_PID_Speed1.error[0];
		
//		if(g_nPodaoFlag > 0 && Flag_Podao == 1)
//		{
//			g_PID_Speed.PID_Out = g_nPodaoSpeed;
//		}	
		if(g_PID_Speed1.PID_Out >= 1000) g_PID_Speed1.PID_Out = 1000 - 0.00001;
		if(g_PID_Speed1.PID_Out <= -1000) g_PID_Speed1.PID_Out = -1000 + 0.00001;
  }
	
//	if(ruku_flag == 3)
//	{
//				g_fSpeedControlOut1 = 0;
//	}else{
  g_fSpeedControlOut1 += (g_PID_Speed1.PID_Out - fSpeedPIDOutOld) / (float)SPEED_PERIOD;
//	}
	
}

void SpeedPID2(uint8 times, float speed_ask)
{
	static float  fSpeedPIDOutOld = 0;
	float fSpeedError = 0;
	float error;
	int index = 1;
	int16 ILimt=10;//10
  if(times == SPEED_PERIOD)
  {
		fSpeedError = speed_ask - averagespeed;
				
		fSpeedError = (fSpeedError > 20 ? 20 : fSpeedError);
		
		error = fSpeedError > 0 ? fSpeedError : -fSpeedError;
		
		index = error > ILimt ? 0 : 1;
		
		fSpeedPIDOutOld = g_PID_Speed2.PID_Out;
		
		g_PID_Speed2.error[0] = fSpeedError;
		
		if(qipao_flag == 1 && Flag_time < 150 && chuku_flag == 2 )
		{
			g_PID_Speed2.PID_Out += (g_PID_Speed2.P) * (g_PID_Speed2.error[0] - g_PID_Speed2.error[1]) + 
													 (g_PID_Speed2.I) * g_PID_Speed2.error[0];
		}
		else if(tingche == 1)
		{
				g_PID_Speed2.PID_Out += (g_PID_Speed2.P+30) * (g_PID_Speed2.error[0] - g_PID_Speed2.error[1]) + 
													 (g_PID_Speed2.I+10) * g_PID_Speed2.error[0];
		}
		else{
			g_PID_Speed2.PID_Out += g_PID_Speed2.P * (g_PID_Speed2.error[0] - g_PID_Speed2.error[1]) + 
												 g_PID_Speed2.I * g_PID_Speed2.error[0] * index;
		}
		
		g_PID_Speed2.error[1] = g_PID_Speed2.error[0];
		
//		if(g_nPodaoFlag > 0 && Flag_Podao == 1)
//		{
//			g_PID_Speed.PID_Out = g_nPodaoSpeed;
//		}	
		if(g_PID_Speed2.PID_Out >= 1000) g_PID_Speed2.PID_Out = 1000 - 0.00001;
		if(g_PID_Speed2.PID_Out <= -1000) g_PID_Speed2.PID_Out = -1000 + 0.00001;
  }
	
//	if(ruku_flag == 3)
//	{
//		g_fSpeedControlOut2 = 0;
//	}else{
  g_fSpeedControlOut2 += (g_PID_Speed2.PID_Out - fSpeedPIDOutOld) / (float)SPEED_PERIOD;
//	}
	
}



//void SpeedControl(void)
//{
////	static uint8 nControltimes;
////	nControltimes ++;
//	
//	SpeedPID1(nControltimes, speed_set);
//	
//	if(nControltimes == SPEED_PERIOD) nControltimes = 0;	
//}

void zhuanxiang()
{
		if(shexiangtou_kongzhi == 1 && dianci_kongzhi == 0)
				{
				CenterMeanValue = now_CenterMeanValue;
				
			if(yuanhuan_flag == 0 && sanchabuxian == 0)
			{
						zhongxiancha = PID_Positional( &turn_outside_PID ,CenterMeanValue,mubiaoCenterMeanVaule );
						gyroz_set=averagespeed*speed_K*zhongxiancha;
						turn_pwm=PID_Positional1( &turn_inside_hhh_PID,gyroz*0.1,gyroz_set);
				}
				else if(yuanhuan_flag == 1)
			{
					zhongxiancha = PID_Positional( &turn_outside_PID ,CenterMeanValue,mubiaoCenterMeanVaule );
					gyroz_set=averagespeed*speed_K*zhongxiancha;
					turn_pwm=PID_Positional1( &turn_inside_yuanhuan_PID,gyroz*0.1,gyroz_set);
			}else if(sanchabuxian == 1)
			{
					zhongxiancha = PID_Positional( &turn_outside_PID ,CenterMeanValue,mubiaoCenterMeanVaule );
					gyroz_set=averagespeed*speed_K*zhongxiancha;
					turn_pwm=PID_Positional1( &turn_inside_sanchalu_PID,gyroz*0.1,gyroz_set);}
				}else if(shexiangtou_kongzhi == 0 && dianci_kongzhi == 1)
				{                     
					radius=PID_Positional( &turn_outside_PID ,c_b_h ,0 );              //转向外环
					gyroz_set=averagespeed*speed_K*radius;                                     //radius为转向半径分之一
					turn_pwm=PID_Positional1( &turn_dianci_PID,gyroz*0.1,gyroz_set);           //转
				}
}