#ifndef APP_COMMONDEF_H_
#define APP_COMMONDEF_H_

typedef signed char int8;
typedef short       int16;
typedef int         int32;
typedef long long   int64;

typedef unsigned char      Uint8;
typedef unsigned short     Uint16;
typedef unsigned int       Uint32;
typedef unsigned long long Uint64;
typedef float              float32;
typedef long double        float64;

#define TRUE  1
#define FALSE 0

#define DSP_CLOCK 200        // 200MHz时钟

#ifdef DSP_CLOCK
#define DSP_CLOCK    200        // 200MHz时钟
#define MAIN_CPU_FRE 200        //单位时钟
#define PWM_CLK_DIV  0
#define PWM_CLOCK    200        // PWM模块时钟周期
#define DBTIME_1140V 30        // 1140V死区时间
#define DCTIME_1140V 8        // 1140V死区补偿
#endif

typedef enum
{
    VEHICLE = 0,
    TESTBED = 1,
    ANALOG  = 2
} COMMAND_SOURCE;

#define SET   0x01
#define CLEAR 0x00

#define INTER_RECORD_NUM 40
#define TASK_RECORD_NUM  4

#define DDL_IRQ_PRIO_DEFAULT_PWM  (DDL_IRQ_PRIO_01)
#define DDL_IRQ_PRIO_DEFAULT_TIM  (DDL_IRQ_PRIO_02)
#define DDL_IRQ_PRIO_DEFAULT_MCAN (DDL_IRQ_PRIO_03)
#define DDL_IRQ_PRIO_DEFAULT_UART (DDL_IRQ_PRIO_15)
#define DDL_IRQ_PRIO_DEFAULT      (DDL_IRQ_PRIO_15)

#define NULL 0

#define PI    3.14159265358979f
#define SQRT3 (1.73205080757f)

#define SQRT3_REC 0.57735026918963f        // 1/sqrt(3) = 0.57735026918963
#define SQRT2_REC 0.7072135785007f        // 1/sqrt(2) = 0.7072135785007
#define THREE_REC 0.3333333333333f
#define REC_9550  0.1047120418848f        // 1000/9550 = 0.7072135785007
#define SQRT2     1.414213562373f        // sqrt(2)

#define _IQ20atan(A) atan(A)

#define _IQ20atan_arm(A, B, C) (C) = atan2((A), (B))
#define _IQatan2(A, B)         atan2(A, B)
#define _IQ20atan2PU(A, B)     ((atan2(A, B) * (1.0f / 6.283185307f)) >= 0.0f ? (atan2(A, B) * (1.0f / 6.283185307f)) : 1.0f + (atan2(A, B) * (1.0f / 6.283185307f)))
#define _IQatan2PU(A, B)       ((atan2(A, B) * (1.0f / 6.283185307f)) >= 0.0f ? (atan2(A, B) * (1.0f / 6.283185307f)) : 1.0f + (atan2(A, B) * (1.0f / 6.283185307f)))

#define _IQ20sin(A)   arm_sin_f32(A)
#define _IQsinPU(A)   arm_sin_f32(A * 6.283185f)
#define _IQ20sinPU(A) arm_sin_f32(A * 6.283185f)

#define _IQ20cos(A)   arm_cos_f32(A)
#define _IQcosPU(A)   arm_cos_f32(A * 6.283185f)
#define _IQ20cosPU(A) arm_cos_f32(A * 6.283185f)

#define UP16LIMIT(var, max, min)               \
    {                                          \
        (var) = (var) > (max) ? (max) : (var); \
        (var) = (var) < (min) ? (min) : (var); \
    }

#define UP16LIMIT_DEFAULT(var, max, min, def)  \
    {                                          \
        (var) = (var) > (max) ? (def) : (var); \
        (var) = (var) < (min) ? (def) : (var); \
    }

//三目运算符是从右往左读
#define UP16MAX(var, a, b, c) ((var) = ((a) >= (b)) ? (((a) >= (c)) ? (a) : (c)) : (((b) >= (c)) ? (b) : (c)))

#define UP16MIN(var, a, b, c) ((var) = ((a) <= (b)) ? (((a) <= (c)) ? (a) : (c)) : (((b) <= (c)) ? (b) : (c)))

#define UP16MAXMIN(var, max, min) \
    {                             \
        if ((var) > (max))        \
        {                         \
            (max) = (var);        \
        }                         \
        else if ((var) < (min))   \
        {                         \
            (min) = (var);        \
        }                         \
    }

#define ABS(X) ((X) < 0 ? (-(X)) : (X))

#define FirstOrder_LPF_Calc(Xn, Yn_1, a)         \
    if (ABS(Xn - Yn_1) < 1)                      \
    {                                            \
        Yn_1 = Xn;                               \
    }                                            \
    else                                         \
    {                                            \
        Yn_1 = (((1.0f - a) * Yn_1)) + (a * Xn); \
    }

extern uint8_t Xor_VerifyData(uint8_t* Buff, uint8_t size);
extern uint8_t SIF_VerifyData(uint8_t* Buff, uint8_t size);
extern void    Max(uint16_t a, uint16_t* max, uint16_t* min);

extern float RadSigned2PI(float x);        // 0
extern float RadSignedPI(float x);
extern float RadSignedPU(float x);

#endif
