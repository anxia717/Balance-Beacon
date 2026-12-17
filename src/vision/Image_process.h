#ifndef _Image_Process_h
#define _Image_Process_h

#include "headfile.h"
#include "common.h"
#include "SEEKFREE_MT9V03X.h"
#define MissLine  0
#define FindLine  1

void tuxianglvbo();

#define data(y, x)  CameraBinary[MT9V03X_H-1-y][x]  //坐标互换

extern float now_CenterMeanValue;
extern float yupan_CenterMeanValue;
extern int8 flag1;
extern int8 flag2;
extern int8 flag3;
extern int8 duan_hang;
extern int8 duan_hang_flag;
extern int8 duan_hang1;
extern int8 duan_hang_x;
extern int8 zhongxianduanhang;
extern float k1;
extern int8 chusanchalu1;
extern int8 chusanchalu2;
extern int8 podao_flag;
extern int8 cheku_flag;

extern int16 yuanhuanhh;
extern int16 sanchahh;
extern int16 podaohh;

extern float gyroz_sum,sum_last;
extern float gyroz_sum_k;

extern float L_Line[60];
extern float R_Line[60];
extern float CenterLine[60];
extern int8 L_Judge[60];
extern int8 R_Judge[60];
extern int8 width_group[60]; 

extern int8 jinsanchalu1;

void Scan_Line();
void image_process();
void qingkong();
float get_CenterValue();
float get_yupanCenterValue();


extern int8 zuojinyuanhuan1;
extern int8 zuojinyuanhuan2;
extern int8 zuojinyuanhuan3;
extern int8 zuojinyuanhuan4;
extern int8 zuojinyuanhuan5;
extern int8 zuojinyuanhuan6;
extern int8 zuojinyuanhuan7;
extern int8 zuochuyuanhuan1;


extern int8 zuoyuanhuandaxiao;
extern int8 youyuanhuandaxiao;

extern int8 youjinyuanhuan1;
extern int8 youjinyuanhuan2;
extern int8 youjinyuanhuan3;
extern int8 youjinyuanhuan4;
extern int8 youjinyuanhuan5;
extern int8 youjinyuanhuan6;
extern int8 youjinyuanhuan7;
extern int8 youchuyuanhuan1;

extern int8 youjincheku1;
extern int8 youjincheku2;
extern int8 youjincheku3;
extern int8 youjincheku4;
extern int8 zuojincheku1;
extern int8 zuojincheku2;
extern int8 zuojincheku3;
extern int8 zuojincheku4;
extern int8 jincheku;

extern int8 jinsanchalu1;
extern int8 jinsanchalu2;
extern int8 jinsanchalu3;

extern int8	yuanhuan_flag;
extern int8 sanchalu_flag;

extern int8 bianmaqijishu_flag;
extern int16 bianmaqi_sum;
extern int8 podao_find;

extern int8 qingbiaozhiwei_flag;
extern int8 chusanchalu_flag;
extern int8 jinyuanhuanbuxianzuo;
extern int8 jinyuanhuanbuxianyou;
extern int8 sanchabuxian;
extern float zhongzhi_hang;
extern int8 sousuoqishihang;
extern int8 youchekubuxian;
extern int8 zuochekubuxian;

extern int8 yuanhuzuigaohang;
extern float yuanhuanzhongxian;
extern int16 jishi;
extern int8 zclcheweizhi;
extern int8 chuanqiu_flag;
extern int8 zhunbeichuanqiu_flag;
extern float old_CenterMeanValue;
extern int8 L_guaidianshu;
extern int8 R_guaidianshu;
extern int8 zongguaidianshu;
extern int8 heidianshu;
extern int8 baidianshu1;
extern int8 baidianshu2;
extern int8 yuanhuansudu;
extern int8 zhongduankaiqi;

extern int8 tiaozhengbuxianyouyuanhuan;
extern int8 tiaozhengbuxianzuoyuanhuan;
extern int8 yibanbuxian;
extern float gaodu;
extern float CenterLiney;
extern float now_CenterMeanValuey;


#endif
