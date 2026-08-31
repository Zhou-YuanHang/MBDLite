#ifndef APP_CURRENTREGEN_H
#define APP_CURRENTREGEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef enum
{
    use_all=0,      //!< Use all shunt measurements
    ignore_a,       //!< Ignore the A phase shunt measurement
    ignore_b,       //!< Ignore the B phase shunt measurement
    ignore_c,       //!< Ignore the C phase shunt measurement
}CURR_IGNORE_SHUNT_ENUM;

typedef struct 
{  
    float                         Iu;
    float                         Iv;
    float                         Iw;
    float                         pwm1;
    float                         pwm2;
    float                         pwm3;
    float                         pwm1_old;
    float                         pwm2_old;
    float                         pwm3_old;
    CURR_IGNORE_SHUNT_ENUM      IgnoreShunt;
    float                         Vlimit;
} CURRENT_REGEN;
				 
#ifdef APP_CURRENTREGEN_C
	#define  APP_CURRENTREGEN_EXTERN
#else
	#define APP_CURRENTREGEN_EXTERN  extern
#endif

APP_CURRENTREGEN_EXTERN  CURRENT_REGEN current_regen;

/*===== 函数定义 =======================*/
APP_CURRENTREGEN_EXTERN  void Current_Regen_Init(CURRENT_REGEN *v);
APP_CURRENTREGEN_EXTERN  void Current_Regen_Calc(CURRENT_REGEN *v);
APP_CURRENTREGEN_EXTERN  void Current_Regen_Judge(CURRENT_REGEN *v);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif 


