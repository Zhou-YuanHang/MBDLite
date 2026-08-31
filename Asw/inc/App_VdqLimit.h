#ifndef APP_VDQLIMIT_H
#define APP_VDQLIMIT_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct 
{
    float Ud_In  ;
    float Uq_In  ;
    float Udq  ;
    float Us_Max	;
    float Us_Limit_Coeff	;
    float Ud_Out  ;
    float Uq_Out  ;
} VDQ_LIMIT_T; 

#ifdef  APP_VDQLIMIT_C
    #define  APP_VDQLIMIT_EXTERN
#else
    #define  APP_VDQLIMIT_EXTERN    extern
#endif

APP_VDQLIMIT_EXTERN    VDQ_LIMIT_T  Vdq_limit;

/*===== 函数定义 =======================*/
APP_VDQLIMIT_EXTERN    void Vdq_Limit_Init(VDQ_LIMIT_T *);
APP_VDQLIMIT_EXTERN    void Vdq_Limit_Calc(void);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif

