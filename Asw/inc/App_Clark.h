#ifndef APP_CLARK_H
#define APP_CLARK_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef enum
{
	AB  = 1 ,//AB电流采样
	ABC = 0 //ABC三相电流都采样
}SAMPLE_NUM;

typedef enum
{
	AB_SAMPLE = 1,    	// 采样AB两相电流
	AC_SAMPLE = 2,		// 采样AC两相电流
	BC_SAMPLE = 3,	    // 采样BC两相电流
	ABC_SAMPLE = 4      // 采样ABC三相电流
} SAMPLE_MODE;

typedef enum
{
	POSITIVE  = 1 ,//电流采样不需要取反
	NEGATIVE = 0 //电流采样需要取反
}SAMPLE_NOR;

typedef struct 
{  
	float  U_Ia;  // Input: phase-a stator variable
	float  U_Ib;	 // Input: phase-b stator variable
	float  U_Ic;	 // Input: phase-b stator variable
	float  alpha;	 // Output: stationary d-axis stator variable
	float  beta;	 // Output: stationary q-axis stator variable
} CLARKE;

#ifdef APP_CLARK_C
	#define  APP_CLARK_EXTERN
#else
	#define APP_CLARK_EXTERN  extern
#endif

APP_CLARK_EXTERN CLARKE clark;

/*===== 函数定义 =======================*/
APP_CLARK_EXTERN void Clarke_Init(CLARKE *clark_handle);
APP_CLARK_EXTERN void Current_Clarke_Calc(void);

#define CLARKE_CALC_AB(v)										\
v.alpha = v.U_Ia;												\
v.beta  = ((v.U_Ia + (v.U_Ib * 2)) * (SQRT3_REC));

#define CLARKE_CALC_AC(v)										\
v.alpha = v.U_Ia;												\
v.beta  = -(((v.U_Ia + (v.U_Ic * 2)) * (SQRT3_REC)));

#define CLARKE_CALC_BC(v)										\
v.alpha = -(v.U_Ib + v.U_Ic);									\
v.beta  = ((v.U_Ib - v.U_Ic) * (SQRT3_REC));

#define CLARKE_CALC_ABC(v)                                          \
v.alpha = (((v.U_Ia * 2)-(v.U_Ib + v.U_Ic)) * (THREE_REC));  \
v.beta  = ((v.U_Ib - v.U_Ic) * (SQRT3_REC));

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_CLARK_H_*/

