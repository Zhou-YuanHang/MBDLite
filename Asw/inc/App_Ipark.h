#ifndef APP_IPARK_H
#define APP_IPARK_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct 
{  
	float  Alpha;  	// Output: stationary d-axis stator variable
	float  Beta;	// Output: stationary q-axis stator variable
	float  Angle;	// Input: rotating angle (rad)
	float  Ds;		// Input: rotating d-axis stator variable
	float  Qs;		// Input: rotating q-axis stator variabl
} IPARK;	            

#ifdef APP_IPARK_C
	#define APP_IPARK_EXTERN
#else
	#define APP_IPARK_EXTERN  extern
#endif

APP_IPARK_EXTERN   IPARK ipark;

/*===== 函数定义 =======================*/
APP_IPARK_EXTERN   void Ipark_Init(IPARK *ipark_handle);
APP_IPARK_EXTERN   void Voltage_iPark_Calc(void);

#define IPARK_CALC(v)      \
		if( (v.Angle > 1) || (v.Angle < 0) )\
		{v.Angle = 0 ;}\
		v.Alpha = (v.Ds * _IQcosPU(v.Angle)) - (v.Qs * _IQsinPU(v.Angle)) ;\
		v.Beta  = (v.Qs * _IQcosPU(v.Angle)) + (v.Ds * _IQsinPU(v.Angle)) ;

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_IPARK_H_*/
