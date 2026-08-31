#ifndef APP_VOLTCALC_H
#define APP_VOLTCALC_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define ONE_THIRD 0.333333f//1/3
#define TWO_THIRD 0.666666f  //2/3
#define INV_SQRT3 0.57735026918963f  //1/sqrt(3)


/*===== 变量定义 =======================*/
typedef struct 
{  
	Uint16  OutOfPhase;
	float  Udc;
	float  MfuncV1;
	float  MfuncV2;
	float  MfuncV3;
	float VphaseA;
	float VphaseB;
	float VphaseC;
	float VAlpha;
	float VBeta;
} VOLT;
				 
#ifdef APP_VOLTCALC_C
	#define  APP_VOLTCALC_EXTERN
#else
	#define APP_VOLTCALC_EXTERN  extern
#endif

APP_VOLTCALC_EXTERN  VOLT  volt;

/*===== 函数定义 =======================*/
APP_VOLTCALC_EXTERN  void Volt_Calc_Init(VOLT *);
APP_VOLTCALC_EXTERN  void Volt_Calc(void);

#define VOLT_CALC(v)\
	if(v.OutOfPhase > 0)\
	{ v.MfuncV1 = -v.MfuncV1;\
	  v.MfuncV2 = -v.MfuncV2;\
	  v.MfuncV3 = -v.MfuncV3;}\
	  v.MfuncV1 =  (v.Udc * v.MfuncV1);\
	  v.MfuncV2 =  (v.Udc * v.MfuncV2);\
	  v.MfuncV3 =  (v.Udc * v.MfuncV3);\
	  v.VphaseA = (TWO_THIRD * v.MfuncV1) - (ONE_THIRD * v.MfuncV2) - (ONE_THIRD * v.MfuncV3);\
	  v.VphaseB = (TWO_THIRD * v.MfuncV2) - (ONE_THIRD * v.MfuncV1) - (ONE_THIRD * v.MfuncV3);\
	  v.VphaseC = (TWO_THIRD * v.MfuncV3) - (ONE_THIRD * v.MfuncV1) - (ONE_THIRD * v.MfuncV2);\
	  v.VAlpha = v.VphaseA;\
	  v.VBeta = (INV_SQRT3 * ((v.VphaseB * 2.0f) + v.VphaseA));

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_VOLT_H_*/
