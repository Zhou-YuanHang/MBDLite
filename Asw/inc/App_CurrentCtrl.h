#ifndef APP_CURRENTCTRL_H
#define APP_CURRENTCTRL_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct   //id预励磁模块
{
    float  mId_Give; //预励磁给定电流id
    float  mIq_Give; //预励磁给定电流id

    float  mId_Fliter; //预励磁给定电流id
    float  mIq_Fliter; //预励磁给定电流id

    float  mInverse_Max_Speed;

}CIRRENT_CTRL_T;


#ifdef APP_CURRENTCTRL_C
    #define  APP_CURRENTCTRL_EXTERN
#else
    #define  APP_CURRENTCTRL_EXTERN   extern
#endif

APP_CURRENTCTRL_EXTERN   CIRRENT_CTRL_T    current_ctrl;

/*===== 函数定义 =======================*/
APP_CURRENTCTRL_EXTERN   void Current_Ctrl_Init(CIRRENT_CTRL_T * current_ctrl_handle);
APP_CURRENTCTRL_EXTERN   void Current_Ctrl(void);


#define GIVE_SLOPE(ref,add ,step) \
		if((ref - add) > step )\
		{add += step ;}\
		else if((ref - add) < -(step))\
		{add -= (step) ;}\
		else\
		{add = ref;}

#define GIVE_SLOPE_DOUBLE_DIR(ref,add ,step1,step2) \
		if((ref - add) > step1 )\
		{add += step1 ;}\
		else if((ref - add) < -(step2))\
		{add -= (step2) ;}\
		else\
		{add = ref;}

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /* APP_CURRENTCTRL_H */
