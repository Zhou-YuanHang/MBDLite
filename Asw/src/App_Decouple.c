#ifndef    APP_DECOUPLE_C
#define    APP_DECOUPLE_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Motor_Decouple_Calc,"ramfuncs");

// 内部函数定义
//============================================


/*********************************************************************
 * 功能描述：ud和uq解耦初始化
 * 输入参数：DECOUPLE_T数据类型变量、参数配置表中参数
 * 输出参数：DECOUPLE_T数据类型变量
 ********************************************************************/
void Motor_Decouple_Init(DECOUPLE_T * decouple_handle)
{
	decouple_handle->mSpd = 0;
	decouple_handle->mUdc = (Param_Cfg_Data.str.base_udc);
	decouple_handle->mUdc_count =  ((SQRT3) * (1.0f))/Param_Cfg_Data.str.base_udc;
	decouple_handle->mId  = 0;
	decouple_handle->mIq  = 0;

	decouple_handle->mLsd      = (0.00001f * Param_Cfg_Data.str.motor_lsd);
	decouple_handle->muLsq     = (0.00001f * Param_Cfg_Data.str.motor_ulsq);//同步机协议中是H
	decouple_handle->mBase_Wr  = (MOTOR_BASE_WR);
	decouple_handle->mWs  = 0;  //滑差
	decouple_handle->mNP       = Param_Cfg_Data.str.motor_np;

	decouple_handle->mBase_Udc = (Param_Cfg_Data.str.base_udc);
	decouple_handle->mBase_Udc_count = ((SQRT3) * (1.0f))/Param_Cfg_Data.str.base_udc;//基准电压的倒数
	decouple_handle->mRotor_Flux    = (0.0001f * Param_Cfg_Data.str.Rotor_Flux); //估计还要乘以系数

   //解耦系数  同步机和异步机不同
	decouple_handle->mUd_coeff =  (0.01f * Param_Cfg_Data.str.Ud_coeff);
	decouple_handle->mUq_coeff =  (0.01f * Param_Cfg_Data.str.Uq_coeff);
	decouple_handle->mUe_coeff =  (0.01f * Param_Cfg_Data.str.Ue_coeff);

    //输出变量
	decouple_handle->mUd  = 0;
	decouple_handle->mUq  = 0;
}

/*********************************************************************
 * 功能描述：ud和uq解耦计算
 * 输入参数：速度、id、iq、滑差角速度、母线实际电压
 * 输出参数：标一化的ud、uq
 ********************************************************************/
void Motor_Decouple_Calc(void)
{
    float tmp_w = 0;
    float tmp_u = 0;
    float tmp_ud= 0;
    float tmp_uq= 0;
	/****************************************************
	*功能：电压解耦前馈
	*****************************************************/
	decouple.mId  = pid_id.Ref;
	decouple.mIq  = pid_iq.Ref;
	decouple.mSpd = speed_calc.Speed_20ms;

	decouple.mWs  = 0 ;  //同步电机无滑差

	/****************************************************
	*功能：电压解耦前馈计算 兼容PM和IM
	*****************************************************/
	//计算电源频率
	tmp_w = (decouple.mSpd * decouple.mBase_Wr) * decouple.mNP  + decouple.mWs ; //电角速度=机械角速度*电机极对数+滑差角速度
	//d轴解耦电压分量
	tmp_u  = ((-tmp_w) * decouple.muLsq);    //同步机：角频率 * q轴电感 *q轴电流
	tmp_ud = ((tmp_u * decouple.mIq) * decouple.mUd_coeff) ;     //异步机：角频率 * 定子漏感 *q轴电流

	tmp_u  = ((decouple.mLsd * decouple.mId) * decouple.mUq_coeff) + (decouple.mRotor_Flux * decouple.mUe_coeff) ;   //同步机：角频率 * （d轴电感 *d轴电流 + 转子磁链 ）
	tmp_uq = (tmp_u * tmp_w) ;

	//电压标幺
	decouple.mUd = (tmp_ud * decouple.mUdc_count);   //考虑到母线波动  并标幺
	decouple.mUq = (tmp_uq * decouple.mUdc_count);
 }


#endif

