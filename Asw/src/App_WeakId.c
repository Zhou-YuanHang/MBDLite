#ifndef APP_WEAKID_C
#define APP_WEAKID_C

// 头文件
//============================================
#include "main.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：实现弱磁数据类型的初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Weak_Id_Init(WEAK_ID_T  *ptr)
{
    float32 tmp = 0;

    ptr->Enable = Param_Cfg_Data.str.weak_calc_enable;    //弱磁使能开关

    /*弱磁最低电流*/
    tmp = (float32)( 0.01 * Param_Cfg_Data.str.id_n);
    ptr->Idf = (tmp);


    //WEAKID_PID控制初始化
    pid_weakid.Kp = (0.001 * Param_Cfg_Data.str.weakid_kp);
    pid_weakid.Ki = (0.001 * Param_Cfg_Data.str.weakid_ki);
    pid_weakid.Kd = 0;
    pid_weakid.Kc = 0;
    pid_weakid.OutMax = (1);
    pid_weakid.OutMin = -(pid_weakid.OutMax);
    Pid_Ctrl_Init(&pid_weakid);

    ptr->k1 = 0;
    ptr->k2 = 0;
    ptr->z  = 0;

    ptr->current_theta = (0.125);

    ptr->Is_Max = (0.01 * Param_Cfg_Data.str.speed_out_max);

    /*弱磁动作点*/
    pid_weakid.Ref = (0.001 * Param_Cfg_Data.str.vdq_dest);

}

/*********************************************************************
 * 功能描述：实现id电流的弱磁
 * 输入参数：弱磁系数
 * 输出参数：弱磁电流id
 ********************************************************************/
__RAM_FUNC void Weak_Id_Calc(WEAK_ID_T *ptr)
//void Weak_Id_Calc(WEAK_ID_T *ptr)
{    
    float is_abs = 0;
    float is_max = 0;
    float k3 = 0;
//    float idr = 0;
    float current_angle = 0;
    float sine_comp = 0;
    float cos_comp = 0;

    ptr->Is_in = pid_spd.Out;
     /*弱磁*/
   /* Uout<Ulim  z=1
    **/
    if(ptr->Enable)//未使用
    {
        pid_weakid.Kp = (0.001) * Param_Cfg_Data.str.weakid_kp;
        pid_weakid.Ki = (0.001) * Param_Cfg_Data.str.weakid_ki;

        pid_weakid.Fdb =  ptr->Uout;
//        pid_weakid.Fdb =  ptr->Uout_lpf;
        PID_INTLIMIT_CALC(pid_weakid);   //采用积分限幅PI
        ptr->z = pid_weakid.Out;
    }
    else
    {
        ptr->z = (1);
    }

    /*Z>0表示未进入降功率弱磁*/
    if(ptr->z >= 0)//使用 zq
    {
        ptr->k1 = ptr->z;
        ptr->k2 = (1);
    }
    else
    {
        ptr->k1 = 0;
        ptr->k2 = (1) + ptr->z;
    }

    k3 = (1) - ptr->k1;  //弱磁百分比
    // k3 = _IQsat(k3,(1),0);
    UP16LIMIT(k3,1,0);
    ptr->k3 = k3;

    /*弱磁Id给定*/
    //v->mtpa.Idr = v->mtpa.Idr - (k3 * v->FluxWeak.Idf);  //Idf = F3-10

    current_angle = ptr->current_theta + (k3 * (0.125f));   //电流角增大 Id减小弱磁
    // current_angle = _IQsat(current_angle,(0.25f),ptr->current_theta);  //最大90°
    UP16LIMIT(current_angle,(0.25f),ptr->current_theta);
    sine_comp = _IQsinPU(current_angle);
    cos_comp  = _IQcosPU(current_angle);

    /*根据电流角分配IdIq*/
    ptr->Idr = ABS(ptr->Is_in * cos_comp);
    ptr->Iqr = (ptr->Is_in * sine_comp);

    /*Z>0表示未进入降功率弱磁*/
    if(ptr->z >= 0)//使用 zq
    {
#if 0
        if(ptr->Idr < v->mtpa.Idr_Smo)
        {
            ptr->Idr = v->mtpa.Idr_Smo;
        }
#else
        if(ptr->Idr < (0.05f))
        {
            ptr->Idr = (0.05f);
        }
#endif
    }
    else
    {
        /*降功率 限制速度环输出*/
        is_max = (ptr->Is_Max * ptr->k2);
        //v->mtpa.AsrOutLim = is_max;

        // ptr->Is_in = _IQsat(ptr->Is_in,is_max,-is_max);  //电流矢量合限幅
        UP16LIMIT(ptr->Is_in,is_max,-is_max);
        is_abs = ABS(ptr->Is_in);

        if(is_abs >= ptr->Idr)
        {
            ptr->Iqr = sqrtf(((is_abs + ptr->Idr) * (is_abs - ptr->Idr)));
        }
        else
        {
            ptr->Iqr = 0;
        }

        if(ptr->Is_in < 0)
        {
            ptr->Iqr = -ptr->Iqr;
        }
   }
}    

#endif 
                       
