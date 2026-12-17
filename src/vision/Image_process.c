#include "Image_process.h"
#include "headfile.h"

//black : 0
//white : 1
float now_CenterMeanValue;
float now_CenterMeanValuey;
float yupan_CenterMeanValue;
float old_CenterMeanValue;
float old_CenterMeanValuey;

float CenterLine[60];
float CenterLiney;

float L_Line[60];
float L_Line1[60];
float R_Line1[60];                      
float R_Line[60];                      
int8 L_Judge[60] = FindLine;
int8 R_Judge[60] = FindLine;										 
uint8 LastCenter = 63;

int8 flag1 = 0,flag2 = 0,flag3 = 0;

int16 podaohh= 0,yuanhuanhh = 0,sanchahh = 0;

int8 cheku_duanhang = 0;
int8 yibanbuxian = 1,jinzuoyuanhuanbuxianqian = 0,jinyouyuanhuanbuxianqian = 0,jinyuanhuanbuxianzuo = 0,chuyuanhuanbuxianzuo = 0,jinyuanhuanbuxianyou = 0,chuyuanhuanbuxianyou = 0,podaochuli = 0;
int8 sanchabuxian = 0;

int8 zuojinyuanhuan1 = 0,zuojinyuanhuan2 = 0,zuojinyuanhuan3 = 0,zuojinyuanhuan4 = 0,zuojinyuanhuan5 = 0,zuojinyuanhuan6 = 0,zuojinyuanhuan7 = 0,zuochuyuanhuan1 = 0;
int8 zuoyuanhuandaxiao = 0,youyuanhuandaxiao = 0;
int8 youjinyuanhuan1 = 0,youjinyuanhuan2 = 0,youjinyuanhuan3 = 0,youjinyuanhuan4 = 0,youjinyuanhuan5 = 0,youjinyuanhuan6 = 0,youjinyuanhuan7 = 0,youchuyuanhuan1 = 0;
int16 jishi = 0;
float yuanhuanzhongxian = 0;

int8 zuojincheku1 = 0,zuojincheku2 = 0,zuojincheku3 = 0,zuojincheku4 = 0;
int8 youjincheku1 = 0,youjincheku2 = 0,youjincheku3 = 0,youjincheku4 = 0;
int8 jincheku  = 0;
int8 youchekubuxian = 0,zuochekubuxian = 0;
int8 jinpodao1 = 0;

int8 jinshizi1 = 0,jinshizi2 = 0,jinshizi3 = 0,chushizi1 = 0;

int8 yuanhuan_find = 1,sanchalu_find = 0,podao_find = 0,shizi_find = 0,cheku_find = 0;

int8 diuxian = 0,diuxianzuo = 0,diuxianyou = 0,saodaoxian = 0;
int8 duan_hang = 0,duan_hang_flag = 0;int8 duan_hang1 = 0;
int8 kaishibuxianhang = 0,kaishibuxianlie = 0;
float k1 = 0;
int8 zhongxianduanhang = 0;

int8 chusanchalu_flag = 1,jinsanchalu_flag = 0;
int8 sanchaluzhuanxiang = 0;                        //0:三岔路左拐  1：三岔路右拐
int8 jinsanchalu1,jinsanchalu2,jinsanchalu3,jinsanchalu4,chusanchalu1 ,chusanchalu2;
int8 podaozhong = 0;
int8 sousuoqishihang;
int8 dayuqianyihang;
int8 xiaoyuqianyihang;
int8 yuanhupanduan = 0;
int8 yuanhupanduan1 = 0;
int8 yuanhuzuigaohang = 0;
int8 yuanhuansudu = 0;
int8 zhunbeichuanqiu_flag = 0,chuanqiu_flag = 0; 

int8 tiaozhengbuxianyouyuanhuan = 0;
int8 tiaozhengbuxianzuoyuanhuan = 0;

int8 bianmaqijishu_flag = 0;
int16 bianmaqi_sum = 0;

int8 chukujieduan = 0;
float zhongzhi_hang = 0;

float gyroz_sum=0,sum_last=0;
float gyroz_sum_k=4.05;

int8 yuanhuan_flag = 0, sanchalu_flag = 0, cheku_flag = 0, podao_flag = 0;

int8 qingbiaozhiwei_flag = 0;
int8 zclcheweizhi = 0;
int8 L_guaidianshu = 0,R_guaidianshu = 0,zongguaidianshu = 0;
int8 heidianshu = 0;
int8 baidianshu1 = 0,baidianshu2 = 0;
int8 zhongduankaiqi = 0;
float gaodu=24;



static int CenterLine_Weight[60]=
{
1,1,1,1,1,1,1,1,1,1,                          //10
10,10,10,10,10,10,10,10,10,10,                          //20
30,30,30,30,30,30,30,30,30,30, 		                      //30
40,40,40,40,40,40,40,40,40,40,	                        //40
30,30,30,30,30,30,30 ,30 ,30 ,30 ,                          //50
10 ,10 ,10 ,10 ,10 ,10 ,10 ,1 ,1 ,1 	
};	    

//static int CenterLine_Weight[60]=
//{
//15,15,15,15,15,15,15,15,15,15,                          //10
//20,20,20,20,20,20,20,20,20,20,                          //20
//15,15,15,15,15,15,15,15,15,15, 		                      //30
//10,10,10,10,10,10,10,10,10,10,	                        //40
//7,7,7,7,7,7,7 ,7 ,7 ,7 ,                          //50
//4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 ,4 	
//};	

int8 width_group[60] = 
{127,127,127,127,127,127,127,127,127,127,
 127,127,127,127,127,127,127,127,127,125,
 123,120,118,116,113,111,108,106,103,101,
 99 ,96 ,94 ,92 ,89 ,87 ,84 ,82 ,80 ,77 ,
 75 ,73 ,71 ,68 ,66 ,64 ,61 ,58 ,55 ,52 ,
 50 ,47 ,45 ,43 ,41 ,39 ,37 ,35 ,33, 31 ,//,42 ,40 ,37 ,34 ,31 ,
	
};

int8 soubaidian1()//左上端白点
{
		int x,y;
		int16 jishu = 0;
		int16 pingjunjishu;
		for(y=60;y<62;y++)
	{
			for(x=10;x<45;x++)
		{
				if(data(y,x) == 1)
				{
						jishu++;
				}
		}
	}
	pingjunjishu = jishu/2;
	return pingjunjishu;
}
int8 soubaidian2()//右上端白点
{
		int x,y;
		int16 jishu = 0;
		int16 pingjunjishu;
		for(y=60;y<62;y++)
	{
			for(x=80;x<115;x++)
		{
				if(data(y,x) == 1)
				{
						jishu++;
				}
		}
	}
	pingjunjishu = jishu/2;
	return pingjunjishu;
}
int8 souheidian()
{
		int x,y;
		int16 jishu = 0;
		int16 pingjunjishu;
		for(y=60;y<62;y++)
	{
			for(x=50;x<75;x++)
		{
				if(data(y,x) == 0)
				{
						jishu++;
				}
		}
	}
	pingjunjishu = jishu/2;
	return pingjunjishu;
}

int8 xunzhaochemo()
{
		int x,y;
		int jishu = 0;
	
		for(y=0;y<3;y++)
	{
			for(x=20;x<100;x++)
		{
				if( (data(y,x) == 1 && data(y,x+1) == 0) || (data(y,x) == 0 && data(y,x+1) == 1) )
				{
						jishu++;
				}
				
//				if(jishu > 5)
//				{
//					break;
//				}
		}
//		if(jishu > 5)
//		{
//				return jishu;;
//		}
		
//		jishu = 0;
		
		if(y == 2)
		{
			return jishu;
		}
	}
}
void banmaxianpanduan()
{
		int x,y;
		int jishu = 0;
	
		for(y=30;y<45;y++)
	{
			for(x=0;x<127;x++)
		{
				if( (data(y,x) == 1 && data(y,x+1) == 0) || (data(y,x) == 0 && data(y,x+1) == 1) )
				{
						jishu++;
				}
				
				if(jishu > 8)
				{
						bianmaqi_sum = 0;
					youjincheku2 = youjincheku1 > 0 ? 1 : 0;
					zuojincheku2 = zuojincheku1 > 0 ? 1 : 0;
					
//					youjincheku3 = youjincheku1 > 0 ? 1 : 0;
//					zuojincheku3 = zuojincheku1 > 0 ? 1 : 0;
					
						gpio_set (Beep, 0);
						sousuoqishihang = y;
						youjinyuanhuan2 = 0;
						zuojinyuanhuan2 = 0;
						sudu = 0;
						speed_set = 0;
//						shexiangtou_kongzhi = 0;
//						dianci_kongzhi = 1;
						tingche = 1;
						time = 0;
						qingbiaozhiwei_flag = 0;
						time = 0;
						break;
				}
		}
		if(jishu > 10)
		{
				break;
		}
		jishu = 0;
		
	}
}

void tuxianglvbo()
{
		int8 jishu = 0;
		int x = 0,y = 0;
		for(y=1;y<59;y++)
	{
			for(x=1;x<126;x++)
		{
				if(data(y-1,x-1) == 1)
				{
						jishu++;
				}
				if(data(y-1,x) == 1)
				{
						jishu++;
				}
				if(data(y-1,x+1) == 1)
				{
						jishu++;
				}
				if(data(y,x-1) == 1)
				{
						jishu++;
				}
				if(data(y,x+1) == 1)
				{
						jishu++;
				}
				if(data(y+1,x-1) == 1)
				{
						jishu++;
				}
				if(data(y+1,x) == 1)
				{
						jishu++;
				}
				if(data(y+1,x+1) == 1)
				{
						jishu++;
				}
				
				if(jishu >= 4)
				{
						data(y,x) = 1;
				}else{
						data(y,x) = 0;
				}
				jishu = 0;
		}
	}
}


float regression(int startline,int endline,int type)
{
	float B;
  if(endline>60)
   {
     endline=60;
   }
  int i;
  float sumX=0,sumY=0,avrX=0,avrY=0 ;
  float num=0,B_up1=0,B_up2=0,B_up,B_down;
	 if(type == 0)                   //中线计算
	 {
			 for(i=startline;i<=endline;i++)
			 {
				 num++;
				 sumX+=i;
				 sumY+=CenterLine[i];
			 }
			avrX=sumX/num;
			avrY=sumY/num;
			B_up=0;
			B_down=0;
			for(i=startline;i<=endline;i++)
			 {
				 B_up1=(float)(CenterLine[i]-avrY);
				 B_up2=i-avrX;
				 B_up+=(float)(10*(B_up1*B_up2));
				 B_up=B_up/100*100;
				 B_down+=(float)(10*((i-avrX)*(i-avrX)));
			 }
			if(B_down==0)
			 {
				 B=0;
			 }
			else
			 {
				 B=B_up/B_down;//16
			 }
			return B;
	 }
	 
	 if(type == 1)                                   //左边线计算
	 {
			for(i=startline;i<=endline;i++)
			 {
				 num++;
				 sumX+=i;
				 sumY+=L_Line[i];
			 }
			avrX=sumX/num;
			avrY=sumY/num;
			B_up=0;
			B_down=0;
			for(i=startline;i<=endline;i++)
			 {
				 B_up1=(float)(L_Line[i]-avrY);
				 B_up2=i-avrX;
				 B_up+=(float)(10*(B_up1*B_up2));
				 B_up=B_up/100*100;
				 B_down+=(float)(10*((i-avrX)*(i-avrX)));
			 }
			if(B_down==0)
			 {
				 B=0;
			 }
			else
			 {
				 B=B_up/B_down;//16
			 }
			return B;
	 }
	 
	 if(type == 2)																	//右边线计算
	 {
			for(i=startline;i<=endline;i++)
			 {
				 num++;
				 sumX+=i;
				 sumY+=R_Line[i];
			 }
			avrX=sumX/num;
			avrY=sumY/num;
			B_up=0;
			B_down=0;
			for(i=startline;i<=endline;i++)
			 {
				 B_up1=(float)(R_Line[i]-avrY);
				 B_up2=i-avrX;
				 B_up+=(float)(10*(B_up1*B_up2));
				 B_up=B_up/100*100;
				 B_down+=(float)(10*((i-avrX)*(i-avrX)));
			 }
			if(B_down==0)
			 {
				 B=0;
			 }
			else
			 {
				 B=B_up/B_down;
			 }
			return B;
	 }
}



int8 souduandian_htb_s(int startline, int finishline, int x)                       //从上到下 黑到白搜断点
{
		int y;
		for(y = startline; y > finishline; y--)
	{
			if(data(y,x) == 1)
			{
					return y;
			}
	}
		return y;
}

int8 souduandian_bth_x(int startline, int finishline, int8 x)                       //从下到上  白到黑搜断点
{
		int y;
		for(y = startline; y < finishline; y++)
	{
			if(data(y,x) == 0)
			{
					return y;
			}
	}
	return y;
}

int8 souduandian_htb_z(int startcul,int finishcul,int y)        //从左到右   黑到白搜断点
{
		int x;
		for(x = startcul; x < finishcul; x++)
	{
			if(data(y,x) == 1)
			{
					return x;
			}
	}
	return x;
}

int8 souduandian_htb_y(int startcul,int finishcul,int y)        //从右到左   黑到白搜断点
{
		int x;
		for(x = startcul; x < finishcul; x--)
	{
			if(data(y,x) == 1)
			{
					return x;
			}
	}
	return x;
}

int8 souduandian_bth_y(int startcul,int finishcul,int y)        //从右到左  白到黑搜断点
{
		int x;
		for(x = startcul;x < finishcul; x--)
	{
			if(data(y,x) == 0)
			{
					return x;
			}
	}
	return x;
}

int8 souduandian_bth_z(int startcul,int finishcul,int y)        //从左到右  白到黑搜断点
{
		int x;
		for(x = startcul;x < finishcul; x++)
	{
			if(data(y,x) == 0)
			{
					return x;
			}
	}
}

float xielv(int8 startline,int8 finishline)
{
		float k;
		k = (L_Line[finishline] - R_Line[startline]) / (finishline - startline);
		return k;
}

void saidaokuandu()
{
		int x,y;
		for(y = 0; y < 60; y++)
	{
			if(y == 0)
			{
					LastCenter = 63;
			}
			
			for(x = LastCenter; x < 127; x++)					//从中间向右扫描
		{
				if(data(y,x) == 0) //白到黑搜断点
				{
						R_Line[y] = x;
						break;
				}
		}
			if(x == 127)
			{		
					R_Line[y] = 127;
			}
			
		  for(x = LastCenter; x > 0; x--) 		//从中间向左扫描
		{
				if(data(y,x) == 0)// && data(y,x-1) == 0)
				{
						L_Line[y] = x;
						break;
				}
		}
			if(x == 0)
			{
					L_Line[y] = 0;
			}
			CenterLine[y] = ( L_Line[y] + R_Line[y] ) / 2;
			width_group[y] = R_Line[y] - L_Line[y];
	}
	
		for(y = 0;y < 60; y++)
	{
			data( y, (int16)CenterLine[y]) = 0;
	}
}


void Scan_Line()
{
		int a=0,b=0;
		int x,y;
		int y1,y2;
		int count = 0,county = 0;
		int found = 0;
		zhongzhi_hang = 60;
		for(y = 0; y < 60; y++)
	{
			

       for(x = 0; x < 127; x++)
			 if(data(y,x) == 1)
			 {
				  a=a+x;
					count=count+1;
					found = 1;
			 }
		
			
//			//*************************************中线处理****************************//
				CenterLine[y] = a / count;
			 if(found == 1)
			 {
				  b=b+y;
					county = county + 1;
				  found = 0;
			 }
	}	
	CenterLiney = b / county;
	//*************************变量置位****************************//
	diuxian = 0,diuxianzuo = 0,diuxianyou = 0,saodaoxian = 0,dayuqianyihang = 0,xiaoyuqianyihang = 0;;
	zhongxianduanhang = 0;
	L_guaidianshu = 0,R_guaidianshu = 0,zongguaidianshu = 0;
	//duan_hang_flag = 0;
	y1 = 0,y2 = 0;
	count = 0;
	county = 0;
}

void image_process()
{
		old_CenterMeanValue = now_CenterMeanValue;
		old_CenterMeanValuey = now_CenterMeanValuey;

		Scan_Line();	
		now_CenterMeanValue = get_CenterValue();
		now_CenterMeanValuey = CenterLiney;
		if( old_CenterMeanValuey < 15  )//	丢灯情况
		{			
				{
					if( gaodu < 26)// 
					gaodu = gaodu + 0.4;
					speed_K1 = 0.3;
					if( su_du > 110)// 
					su_du = su_du - 2.5;
				}
		}
		else if( old_CenterMeanValuey  > 15 ) 		//踩灯
		{
			if( gaodu > 18)// 
			gaodu = gaodu - 0.3;	
			if( su_du < 140)// 
			su_du = su_du + 3 ;
		}
			

//				yupan_CenterMeanValue = get_yupanCenterValue();
	
	
		
//		saidaokuandu();
}


float get_CenterValue()
{
	float CenterSum = 0.0, WeightSum = 0.0,CenterMeanValue = 0.0;  
	int i = 0;
	
//	if(chusanchalu2 == 1 || jinsanchalu4 == 1)
//	{
//				for(i = 0; i < 25; i++)
//		{
//				CenterSum += CenterLine[i] * CenterLine_Weight[i];
//				WeightSum += CenterLine_Weight[i];
//		}
//	}else{
	
	for(i = 0; i < zhongzhi_hang; i++)
	{
			if(CenterLine[i]!=0)
			{
				CenterSum += CenterLine[i] * CenterLine_Weight[i];
				WeightSum += CenterLine_Weight[i];
			}
	}
//	}
	if(WeightSum != 0) CenterMeanValue = (CenterSum/WeightSum); 
	return CenterMeanValue;
}


float get_yupanCenterValue()
{
			float CenterSum = 0.0, WeightSum = 0.0,CenterMeanValue = 0.0;  
	int i = 0;
	
//	if(chusanchalu2 == 1 || jinsanchalu4 == 1)
//	{
//				for(i = 0; i < 25; i++)
//		{

//				CenterSum += CenterLine[i] * CenterLine_Weight[i];
//				WeightSum += CenterLine_Weight[i];
//		
//		}
//	}else{
	
	for(i = zhongzhi_hang-2; i < zhongzhi_hang; i++)
	{

			CenterSum += CenterLine[i] * CenterLine_Weight[i];
			WeightSum += CenterLine_Weight[i];	
	
	}
//	}
	if(WeightSum != 0) CenterMeanValue = (CenterSum/WeightSum); 
	return CenterMeanValue;
}