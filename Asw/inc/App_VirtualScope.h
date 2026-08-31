#ifndef APP_VIRTUALSCOPE_H
#define APP_VIRTUALSCOPE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define CH_NUM 6

#define U16MSB(x)                    ( (Uint8)( ((Uint16)(x) >> 8) & (Uint16)0x00ff ) )
#define U16LSB(x)                       ( (Uint8)( (Uint16)(x) & (Uint16)0x00ff  ) )

/*===== 变量定义 =======================*/
typedef enum{
    VISUAL_SCOPE_MODE,      //虚拟示波器
    VLOT_PLUS_MODE,             //伏特加
}VSCOPE_MODE_ENUM;

typedef struct
{
    Uint16              En;
    int16               prescaler;
    int16               skip_cnt;
    Uint16              ch_sel[CH_NUM];
    int32               ch_scale[CH_NUM];
    float32               ch_dat[CH_NUM];
    VSCOPE_MODE_ENUM    Mode_Now;
    VSCOPE_MODE_ENUM    Mode_Set;
}VSCOPE_STRUCT;


/*
要点提示:
1. float和unsigned long具有相同的数据结构长度
2. union据类型里的数据存放在相同的物理空间
*/
typedef union
{
    float32                 fdata;
    unsigned long           ldata;
}FloatLongType;


typedef struct
{
    Uint16  x0[4];
    Uint16  x1[4];
    Uint16  x2[4];
}DATA_BUFF_STRUCT;

typedef struct
{
    FloatLongType  Ch[6];
}DATALOG_STRUCT;


#ifdef APP_VIRTUALSCOPE_C
    #define  APP_VIRTUALSCOPE_EXTERN
#else
    #define APP_VIRTUALSCOPE_EXTERN  extern
#endif

APP_VIRTUALSCOPE_EXTERN VSCOPE_STRUCT vScpoe;

/*===== 函数定义 =======================*/
APP_VIRTUALSCOPE_EXTERN void vScope_Init(VSCOPE_STRUCT *v);
APP_VIRTUALSCOPE_EXTERN void vScope_ReInit(VSCOPE_STRUCT *v);
APP_VIRTUALSCOPE_EXTERN void vScope_Send(VSCOPE_STRUCT *v);
APP_VIRTUALSCOPE_EXTERN void vScope_Send_DMA(VSCOPE_STRUCT *v);
APP_VIRTUALSCOPE_EXTERN void vScope_Sample(VSCOPE_STRUCT *v);


#ifdef __cplusplus
}
#endif /* extern "C" */

#endif /*APP_VIRTUALSCOPE_H_*/



