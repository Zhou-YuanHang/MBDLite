#ifndef APP_VDQCALC_H
#define APP_VDQCALC_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct
{
	float mVdWeak; //Vaf电流
	float mVqWeak; //Vbeta电流

	float mVdq_k;  //Kv 滤波系数

	float mVdq  ; //电压圆--标幺
	float mVdq1 ;

	float UdFilt; //Ud滤波后电压
	float UqFilt;	//Uq滤波后电压

}VDQ_CALC_T;

#ifdef  APP_VDQCALC_C
    #define  APP_VDQCALC_EXTERN
#else
    #define  APP_VDQCALC_EXTERN    extern
#endif

APP_VDQCALC_EXTERN    VDQ_CALC_T  vdq_calc;

/*===== 函数定义 =======================*/
APP_VDQCALC_EXTERN    void Vdq_Calc_Init(VDQ_CALC_T *);
APP_VDQCALC_EXTERN    void Vdq_Calc(void);

/*********************************************************
 *功能：计算相电压vdq1子模块
 *输入：反PARK变化的vd,vq
 *输出：vdq
*********************************************************/
#define VDQ_VOLT_CALC(v)     \
		v.mVdq   = sqrtf((v.mVdWeak * v.mVdWeak) + (v.mVqWeak *v.mVqWeak));\
		FirstOrder_LPF_Calc(v.mVdq, v.mVdq1, v.mVdq_k);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

