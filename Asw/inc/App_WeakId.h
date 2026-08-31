#ifndef APP_WEAKID_H
#define APP_WEAKID_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/


/*===== 变量定义 =======================*/
typedef struct 
{
    Uint16              Enable;
    float                 Idf;
    float                 Uout;
    float                 Uout_lpf;
    float                 IqErr;
    float                 k1;
    float                 k2;
    float                 z;
    float                 k3;
    float                 current_theta;
    float                 Idr;
    float                 Iqr;
    float                 Is_in;
    float                 Is_Max;
} WEAK_ID_T;

#ifdef	APP_WEAKID_C
    #define  APP_WEAKID_EXTERN
#else
    #define APP_WEAKID_EXTERN   extern
#endif

APP_WEAKID_EXTERN   WEAK_ID_T  weak_id ;

/*===== 函数定义 =======================*/
APP_WEAKID_EXTERN   void Weak_Id_Init(WEAK_ID_T * ) ;
APP_WEAKID_EXTERN   void Weak_Id_Calc(WEAK_ID_T * );

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif  
