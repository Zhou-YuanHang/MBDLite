#ifndef APP_PID_H
#define APP_PID_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

/*===== 变量定义 =======================*/
typedef struct
{
    float Ref;              // Input: Reference input
    float Fdb;              // Input: Feedback input
    float Err;              // Variable: Error
    float Kp;               // Parameter: Proportional gain
    float Up;               // Variable: Proportional output
    float Ui;               // Variable: Integral output
    float Ud;               // Variable: Derivative output
    float OutPreSat;        // Variable: Pre-saturated output
    float OutMax;           // Parameter: Maximum output
    float OutMin;           // Parameter: Minimum output
    float Out;              // Output: PID output
    float SatErr;           // Variable: Saturated difference
    float Ki;               // Parameter: Integral gain
    float Kc;               // Parameter: Integral correction gain
    float Kd;               // Parameter: Derivative gain
    float Up1;              // History: Previous proportional output

    float Ui_1;        //测试过程中需要观察积分量
} PIDREG_T;

#ifdef APP_PID_C
#define APP_PID_EXTERN
#else
#define APP_PID_EXTERN extern
#endif

APP_PID_EXTERN PIDREG_T pid_id;
APP_PID_EXTERN PIDREG_T pid_iq;
APP_PID_EXTERN PIDREG_T pid_spd;
APP_PID_EXTERN PIDREG_T pid_Volt;
APP_PID_EXTERN PIDREG_T pid_pll;
APP_PID_EXTERN PIDREG_T hfi_pid_id;
APP_PID_EXTERN PIDREG_T hfi_pid_iq;
APP_PID_EXTERN PIDREG_T cro_sat;
APP_PID_EXTERN PIDREG_T pid_weakid;
APP_PID_EXTERN PIDREG_T pid_enc_pll;
APP_PID_EXTERN PIDREG_T pid_ld_est;
APP_PID_EXTERN PIDREG_T pid_lq_est;
/*===== 函数定义 =======================*/
APP_PID_EXTERN void Pid_Ctrl_Init(PIDREG_T*);
APP_PID_EXTERN void Pid_Parameter_Init(void);

#if 0
#define PID_CALC(v)                       \
    v.Err = v.Ref - v.Fdb;                \
    v.Up  = _IQmpy(v.Kp, v.Err);          \
    v.Ui  = v.Ui + _IQmpy(v.Ki, v.Up);    \
    UP16LIMIT(v.Ui, v.OutMax, v.OutMin);  \
    v.Ud  = _IQmpy(v.Kd, (v.Up - v.Up1)); \
    v.Out = v.Up + v.Ui + v.Ud;           \
    UP16LIMIT(v.Out, v.OutMax, v.OutMin); \
    v.Up1 = v.Up;
#endif

#define PID_CALC(v)                                                    \
    {                                                                  \
        v.Err = v.Ref - v.Fdb;                                         \
        v.Up  = v.Kp * v.Err;                                          \
        if (v.OutPreSat <= v.OutMax && v.OutPreSat >= v.OutMin)        \
        {                                                              \
            v.Ui = v.Ui + (v.Ki * v.Up);                               \
        }                                                              \
        else if (v.OutPreSat > v.OutMax)                               \
        {                                                              \
            if (v.Err < 0)                                             \
            {                                                          \
                v.Ui = v.Ui + (v.Ki * v.Up);                           \
            }                                                          \
        }                                                              \
        else                                                           \
        {                                                              \
            if (v.Err > 0)                                             \
            {                                                          \
                v.Ui = v.Ui + (v.Ki * v.Up);                           \
            }                                                          \
        }                                                              \
        v.OutPreSat = v.Up + v.Ui;                                     \
        /*v.OutPreSat= v.Up + v.Ui + (v.Kc * v.SatErr);*/              \
        /*  p.Out = _IQsat(p.OutPreSat, p.OutMax, p.OutMin);      \ */ \
        v.Out = v.OutPreSat;                                           \
        UP16LIMIT(v.Out, v.OutMax, v.OutMin);                          \
        v.SatErr = v.Out - v.OutPreSat;                                \
        v.Up1    = v.Up;                                               \
    }

#define PID_INTLIMIT_CALC(v)                                           \
    {                                                                  \
        v.Err = v.Ref - v.Fdb;                                         \
        v.Up  = (v.Kp * v.Err);                                        \
        if (v.OutPreSat <= v.OutMax && v.OutPreSat >= v.OutMin)        \
        {                                                              \
            v.Ui = v.Ui + (v.Ki * v.Up);                               \
        }                                                              \
        else if (v.OutPreSat > v.OutMax)                               \
        {                                                              \
            if (v.Err < 0)                                             \
            {                                                          \
                v.Ui = v.Ui + (v.Ki * v.Up);                           \
            }                                                          \
        }                                                              \
        else                                                           \
        {                                                              \
            if (v.Err > 0)                                             \
            {                                                          \
                v.Ui = v.Ui + (v.Ki * v.Up);                           \
            }                                                          \
        }                                                              \
        UP16LIMIT(v.Ui, v.OutMax, v.OutMin);                           \
        v.OutPreSat = v.Up + v.Ui;                                     \
        /*v.OutPreSat= v.Up + v.Ui + (v.Kc * v.SatErr);*/              \
        /*  p.Out = _IQsat(p.OutPreSat, p.OutMax, p.OutMin);      \ */ \
        v.Out = v.OutPreSat;                                           \
        UP16LIMIT(v.Out, v.OutMax, v.OutMin);                          \
        v.SatErr = v.Out - v.OutPreSat;                                \
        v.Up1    = v.Up;                                               \
    }

#define PID_CALC_Q20(p)                                                \
    {                                                                  \
        p.Err = p.Ref - p.Fdb;                                         \
        p.Up  = (p.Kp * p.Err);                                        \
        if (p.OutPreSat <= p.OutMax && p.OutPreSat >= p.OutMin)        \
        {                                                              \
            p.Ui = p.Ui + (p.Ki * p.Up);                               \
        }                                                              \
        else if (p.OutPreSat > p.OutMax)                               \
        {                                                              \
            if (p.Ki * p.Up < 0)                                       \
            {                                                          \
                p.Ui = p.Ui + (p.Ki * p.Up);                           \
            }                                                          \
        }                                                              \
        else                                                           \
        {                                                              \
            if (p.Ki * p.Up > 0)                                       \
            {                                                          \
                p.Ui = p.Ui + (p.Ki * p.Up);                           \
            }                                                          \
        }                                                              \
        p.OutPreSat = p.Up + p.Ui;                                     \
        /*  p.Out = _IQsat(p.OutPreSat, p.OutMax, p.OutMin);      \ */ \
        p.Out = p.OutPreSat;                                           \
        UP16LIMIT(p.Out, p.OutMax, p.OutMin);                          \
        p.SatErr = p.Out - p.OutPreSat;                                \
        p.Up1    = p.Up;                                               \
    }

#define PID_MACRO(p)                                                   \
    {                                                                  \
        p.Err = p.Ref - p.Fdb;                                         \
        p.Up  = (p.Kp * p.Err);                                        \
        if (p.OutPreSat <= p.OutMax && p.OutPreSat >= p.OutMin)        \
        {                                                              \
            p.Ui = p.Ui + (p.Ki * p.Up);                               \
        }                                                              \
        else if (p.OutPreSat > p.OutMax)                               \
        {                                                              \
            if (p.Err < 0)                                             \
            {                                                          \
                p.Ui = p.Ui + (p.Ki * p.Up);                           \
            }                                                          \
        }                                                              \
        else                                                           \
        {                                                              \
            if (p.Err > 0)                                             \
            {                                                          \
                p.Ui = p.Ui + (p.Ki * p.Up);                           \
            }                                                          \
        }                                                              \
        p.OutPreSat = p.Up + p.Ui;                                     \
        /*  p.Out = _IQsat(p.OutPreSat, p.OutMax, p.OutMin);      \ */ \
        p.Out = p.OutPreSat;                                           \
        UP16LIMIT(p.Out, p.OutMax, p.OutMin);                          \
        p.SatErr = p.Out - p.OutPreSat;                                \
        p.Up1    = p.Up;                                               \
    }

#define PID_INC_CALC_Q15(v)                           \
    v.Err = v.Ref - v.Fdb;                            \
    v.Up  = (v.Kp * v.Err);                           \
    v.Ui  = (v.Ki * v.Up);                            \
    v.Ud  = 0;                                        \
    v.Out = v.Up - v.Up1 + v.Ui + v.Ud + v.OutPreSat; \
    UP16LIMIT(v.Out, v.OutMax, v.OutMin);             \
    v.Up1 = v.Up;

#define PID_INC_CALC_Q20(v)                           \
    v.Err = v.Ref - v.Fdb;                            \
    v.Up  = (v.Kp * v.Err);                           \
    v.Ui  = (v.Ki * v.Up);                            \
    v.Ud  = 0;                                        \
    v.Out = v.Up - v.Up1 + v.Ui + v.Ud + v.OutPreSat; \
    UP16LIMIT(v.Out, v.OutMax, v.OutMin);             \
    v.Up1 = v.Up;

#define PID_INC_CALC_Q24(v)                           \
    v.Err = v.Ref - v.Fdb;                            \
    v.Up  = (v.Kp * v.Err);                           \
    v.Ui  = (v.Ki * v.Up);                            \
    v.Ud  = 0;                                        \
    v.Out = v.Up - v.Up1 + v.Ui + v.Ud + v.OutPreSat; \
    UP16LIMIT(v.Out, v.OutMax, v.OutMin);             \
    v.Up1 = v.Up;


#define PID_AW_CALC(v)                                             \
    v.Err = v.Ref - v.Fdb;                                         \
    v.Up  = (v.Kp * v.Err);                                        \
    v.Ui  = v.Ui + (v.Ki * v.Up) + (v.Kc * (v.Out - v.OutPreSat)); \
    UP16LIMIT(v.Ui, v.OutMax, v.OutMin);                           \
    v.Ud        = (v.Kd * (v.Up - v.Up1));                         \
    v.OutPreSat = v.Up + v.Ui + v.Ud;                              \
    v.Out       = v.OutPreSat;                                     \
    UP16LIMIT(v.Out, v.OutMax, v.OutMin);                          \
    v.Up1 = v.Up;


#if 0
#define PID_CALC(v)                                                   \
    v.Err       = v.Ref - v.Fdb;                                      \
    v.Up        = _IQmpy(v.Kp, v.Err);                                \
    v.Ui        = v.Ui + _IQmpy(v.Ki, v.Up) + _IQmpy(v.Kc, v.SatErr); \
    v.OutPreSat = v.Up + v.Ui;                                        \
    if (v.OutPreSat > v.OutMax)                                       \
    {                                                                 \
        v.Out = v.OutMax;                                             \
    }                                                                 \
    else if (v.OutPreSat < v.OutMin)                                  \
    {                                                                 \
        v.Out = v.OutMin;                                             \
    }                                                                 \
    else                                                              \
    {                                                                 \
        v.Out = v.OutPreSat;                                          \
    }                                                                 \
    v.SatErr = v.Out - v.OutPreSat;                                   \
    v.Up1    = v.Up;	


/****************************************************************
功能描述：PID调节初计算
返回值：   None
参数：     None
****************************************************************/
inline void Pid_Ctrl_Calc(PIDREG_T *ptr)
{	
	ptr->Err = ptr->Ref - ptr->Fdb;           // Compute the error
    
	ptr->Up = ptr->Kp * ptr->Err;            // Compute the proportional output
 
	ptr->Ui = ptr->Ui + ptr->Ki * ptr->Up + ptr->Kc * ptr->SatErr;  // Compute the integral output
 
    ptr->Ud = ptr->Kd * (ptr->Up - ptr->Up1);    // Compute the derivative output
 
    ptr->OutPreSat = ptr->Up + ptr->Ui + ptr->Ud;       // Compute the pre-saturated output
 
    if (ptr->OutPreSat > ptr->OutMax)        // Saturate the output
    {           
    	ptr->Out =  ptr->OutMax;
    }else if(ptr->OutPreSat < ptr->OutMin)
    {
    	ptr->Out =  ptr->OutMin;
    }else
    {
		ptr->Out = ptr->OutPreSat;
    }                
  
    ptr->SatErr = ptr->Out - ptr->OutPreSat;      // Compute the saturate difference
 
    ptr->Up1 = ptr->Up;     // Update the previous proportional output
}
#endif

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_PID_H_*/
