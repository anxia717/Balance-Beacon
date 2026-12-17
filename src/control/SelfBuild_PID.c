#include "SelfBuild_PID.h"

PID1 g_PID_Speed1={15,//23
                0.225,//0.25
                0.0,
                0,0,0,
                0,0}
;
PID1 g_PID_Speed2={15,//16
                0.225,//0.23
                0.0,
                0,0,0,
                0,0}
;


PID PWM_PID = { // (one)
					13.0,   //    
	        0.2,   //    0.025
	        0.00,   //                    
          999,  //MAX
          -999, //MIN
};

PID turn_inside_sudu_PID={
			3,		//	P
			0.5,//			I
			0,//	D
			1000,//
			-1000,//
};
PID turn_inside_jiaodu_PID={
			8.75,//	P
			0,//
			5,//	D
			500,//
			-500,//
};
PID turn_inside_jiaosudu_PID={
			5,//  P
			0.09,//	I
			0,//
			1000,//
			-999,//
};
/***********转向内环************/
PID turn_inside_hhh_PID={            //

		0.25,//P         0.47
	  0.00,//I      
		3.00,//D         4.90       D调高会剧烈抖动 调小对转向的抑制作用变小 当P过大时有可能出现左右摇摆
	  10000,//MAX  
	 -10000,//MIN
};


PID turn_inside_hhh1_PID={            //

		0.23 ,//P         
	  0.00,//I      
		1.00,//D                D调高会剧烈抖动 调小对转向的抑制作用变小 当P过大时有可能出现左右摇摆
	  10000,//MAX  
	 -10000,//MIN
};

PID turn_inside_zhidao_PID={            //

		0.30,//P         1.4
	  0.00,//I      
		0.20,//D         0.4       D调高会剧烈抖动 调小对转向的抑制作用变小 当P过大时有可能出现左右摇摆
	  5000,//MAX  
	 -5000,//MIN
};


PID turn_inside_xiaowandao_PID={            //

		0.52,//P         2.4
	  0.00,//I      
		0.35,//D         0.40       D调高会剧烈抖动 调小对转向的抑制作用变小 当P过大时有可能出现左右摇摆
	  5000,//MAX  
	 -5000,//MIN
};

PID turn_inside_dawandao_PID={            //

		0.70,//P         0.8
	  0.00,//I      
		0.50,//D          1.35       D调高会剧烈抖动 调小对转向的抑制作用变小 当P过大时有可能出现左右摇摆
	  5000,//MAX  
	 -5000,//MIN
};

PID turn_inside_yuanhuan_PID={
	
		0.47,//0.23
		0.00,
		3.10,//0.5
		10000,
	 -10000,
};

PID turn_inside_sanchalu_PID={
	
	0.29,
	0.00,
	3.50,
  10000,
 -10000,
};

PID turn_inside_cheku_PID={
	
	3.50,
	0.00,
	7.50,
	5000,
 -5000,
};

PID turn_dianci_PID={            //speed100

	  0.05,//P   0.03  控制转向力度
	  0.00,//I      0
	  0.5,//D      0.66     控制转向回调速度 （太大会导致车身剧烈抖动）  尽量小
	  1000,//MAX1500  不要动
	 -1000,//MIN1500
};
PID turn_inside_PID={            //speed100

	  0.045,//P   0.03  控制转向力度
	  0.00,//I      0
	  0.5,//D      0.66     控制转向回调速度 （太大会导致车身剧烈抖动）  尽量小
	  1000,//MAX1500  不要动
	 -1000,//MIN1500
};
PID turn_jiasu_PID={            //speed100

	  0.10,//P   0.03  控制转向力度
	  0.00,//I      0
	  0.66,//D      0.66     控制转向回调速度 （太大会导致车身剧烈抖动）  尽量小
	  1000,//MAX1500  不要动
	 -1000,//MIN1500
};
PID turn_gaosu_PID={            //speed100

	  0.04,//P   0.03  控制转向力度
	  0.00,//I      0
	  0.5,//D      0.66     控制转向回调速度 （太大会导致车身剧烈抖动）  尽量小
	  1000,//MAX1500  不要动
	 -1000,//MIN1500
};



/********转向外环****************/
PID turn_outside_PID={

	 1.00,//P 1
	 0.00,//I
	 0.00,//D
	 100,//MAX
	-100,//MIN
};

float PID_Incremental1(PID* PID_Ptr, float speed_real, float speed_ask)//积分分离PID
{
	int16 index;
	int16 error; 
  PID_Ptr->error[0] = speed_ask - speed_real;//PID_Ptr->error[0]为当前误差，PID_Ptr->error[1]为上一次误差，PID_Ptr->error[2]为上两次误差
	error = PID_Ptr->error[0] > 0 ? PID_Ptr->error[0] : -PID_Ptr->error[0];
	index = error > 20 ? 0 : 1;
	if(Flag_time < 500)
	{
  PID_Ptr->Ad_value = (PID_Ptr->P+5)*(PID_Ptr->error[0] - PID_Ptr->error[1]) + 
                      (PID_Ptr->I+1)* PID_Ptr->error[0] +
                      PID_Ptr->D * (PID_Ptr->error[0] - 2 * PID_Ptr->error[1] + PID_Ptr->error[2]);//计算PID增量
	}else{
	PID_Ptr->Ad_value = PID_Ptr->P*(PID_Ptr->error[0] - PID_Ptr->error[1]) + 
											PID_Ptr->I * PID_Ptr->error[0] * index +
                      PID_Ptr->D * (PID_Ptr->error[0] - 2 * PID_Ptr->error[1] + PID_Ptr->error[2]);//计算PID增量
	}
  
  PID_Ptr->error[2] = PID_Ptr->error[1];//这两句话顺序对换会出错
  PID_Ptr->error[1] = PID_Ptr->error[0];
  
  PID_Ptr->PID_Out += PID_Ptr->Ad_value;//计算PID
  
  if(PID_Ptr->PID_Out >PID_Ptr->MAX) PID_Ptr->PID_Out =PID_Ptr-> MAX;//PID限幅
  if(PID_Ptr->PID_Out <PID_Ptr->MIN) PID_Ptr->PID_Out =PID_Ptr-> MIN;
  
  return PID_Ptr->PID_Out;
}

float PID_Positional(PID* PID_Ptr, float speed_real, float speed_ask)//位置式PID
{
  float Positional = 0;
	
  PID_Ptr->error[0] = speed_ask - speed_real;//PID_Ptr->error[0]为当前误差，PID_Ptr->error[1]为上一次误差，PID_Ptr->error[2]为误差积分
  
	PID_Ptr->error[2] += PID_Ptr->error[0];
  if(PID_Ptr->error[2] >  50) PID_Ptr->error[2] = 50;//一般这里还会有积分限幅
  if(PID_Ptr->error[2]  <  -50) PID_Ptr->error[2] = -50;
	
  Positional = PID_Ptr->P * PID_Ptr->error[0] + 
                     PID_Ptr->I * PID_Ptr->error[2] +
                     PID_Ptr->D * (PID_Ptr->error[0] - PID_Ptr->error[1]);//计算PID
  
  PID_Ptr->error[1] = PID_Ptr->error[0];
  if(Positional >PID_Ptr-> MAX) Positional =PID_Ptr-> MAX;//PID限幅
  if(Positional <PID_Ptr-> MIN) Positional =PID_Ptr-> MIN;
  
  return  Positional;
}
float dongtai_P;
float PID_Positional1(PID* PID_Ptr, float speed_real, float speed_ask)//微分先行位置式PID
{
  float Positional = 0;
	zhongxiancha = zhongxiancha > 0 ? zhongxiancha : -zhongxiancha;
	dongtai_P = PID_Ptr->P + (float)zhongxiancha / 300;
	
  PID_Ptr->error[0] = speed_ask - speed_real;//PID_Ptr->error[0]为当前误差，PID_Ptr->error[1]为上一次误差，PID_Ptr->error[2]为误差积分
  
    PID_Ptr->error[2] += PID_Ptr->error[0];
  if(PID_Ptr->error[2] >  50) PID_Ptr->error[2] = 50;//一般这里还会有积分限幅
  if(PID_Ptr->error[2]  <  -50) PID_Ptr->error[2] = -50;
  PID_Ptr->now_d_val=PID_Ptr->D * 0.7*(PID_Ptr->error[0] - PID_Ptr->error[1])+0.3*PID_Ptr->last_d_val;
  Positional = dongtai_P * PID_Ptr->error[0] + 
                     PID_Ptr->I * PID_Ptr->error[2] +
                     PID_Ptr->now_d_val;//计算PID
  PID_Ptr->last_d_val=PID_Ptr->now_d_val;
  PID_Ptr->error[1] = PID_Ptr->error[0];
  if(Positional >PID_Ptr-> MAX) Positional =PID_Ptr-> MAX;//PID限幅
  if(Positional <PID_Ptr-> MIN) Positional =PID_Ptr-> MIN;
  
  return  Positional;
}

float PID_Incremental(PID* PID_Ptr, float speed_real, float speed_ask)//增量式PID
{
  PID_Ptr->error[0] = speed_ask - speed_real;//PID_Ptr->error[0]为当前误差，PID_Ptr->error[1]为上一次误差，PID_Ptr->error[2]为上两次误差
  PID_Ptr->Ad_value = PID_Ptr->P*(PID_Ptr->error[0] - PID_Ptr->error[1]) + 
                      PID_Ptr->I * PID_Ptr->error[0] +
                      PID_Ptr->D * (PID_Ptr->error[0] - 2 * PID_Ptr->error[1] + PID_Ptr->error[2]);//计算PID增量
  
  PID_Ptr->error[2] = PID_Ptr->error[1];//这两句话顺序对换会出错
  PID_Ptr->error[1] = PID_Ptr->error[0];
  
  PID_Ptr->PID_Out += PID_Ptr->Ad_value;//计算PID
  
  if(PID_Ptr->PID_Out >PID_Ptr->MAX) PID_Ptr->PID_Out =PID_Ptr-> MAX;//PID限幅
  if(PID_Ptr->PID_Out <PID_Ptr->MIN) PID_Ptr->PID_Out =PID_Ptr-> MIN;
  
  return PID_Ptr->PID_Out;
}

// PID参数初始化
void PID_Parameter_Init(PID *sptr)
{
	sptr->error[0]  = 0;
	sptr->error[1]  = 0;
	sptr->error[2]  = 0;
	sptr->Ad_value = 0;	//Error[-2]	
	sptr->PID_Out = 0;
	sptr->SumError= 0;
}