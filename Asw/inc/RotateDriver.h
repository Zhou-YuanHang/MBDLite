#ifndef ROTATEDRIVER_H
#define ROTATEDRIVER_H
/*===== 文件引用  ====================*/
// #include "DSP2803x_Device.h"     // DSP2803x Headerfile Include File
// #include "DSP2803x_Examples.h"
// #include "App_ParamConfig.h"
// #include "main.h"
// #define ROTATE_BITS  10	//编码器精度设置
// #define ROTATE_MAX_POS (1<<ROTATE_BITS)
// #define ROTATE_MAX_BORDER (ROTATE_MAX_POS>>2) //0.25倍最大位置
// #define SPI_DATA_SHIFT (16-ROTATE_BITS)

#define ACE_CACL_DELAY 5        // 延迟5个周期开始计算加速度

enum
{
    ROTATE_12Bit = 0,        // 12位精度
    ROTATE_10Bit = 1         // 10位精度
};

typedef struct
{
    Uint16 Rotate_Bits;
    Uint16 Rotate_Max_Pos;        // 最大
    int16  Rotate_Max_Border;
    Uint16 Spi_Data_Shit;

} Rotate_Resolution;

typedef struct
{
    // 可配置变量
    int16  PosAce_max;        // 位置增量的增量最大值
    Uint16 set_aglefg;        // 是否手动设置角度标识
    Uint16 set_angle;         // 手工设置角度值
    Uint16 aceCalc;
    Uint16 RotateDir;        // 旋变方向，
    Uint16 Status;
    // 输出变量
    int32 PosNew;                 // 位置 输出
    int32 PosOld;                 // 上一次位置
    int32 PosInit;                // 最初位置值，QEP切换时使用
    int32 PosStart;               // 开始读取时位置值，计算角度时使用
    int16 PosDelt;                // 位置增量
    int16 PosDeltOld;             // 上一次位置增量
    int16 PosAce;                 // 加速度
    int32 Resolver_PosNew;        // 旋变读取的最新位置角

    Rotate_Resolution rotate_resolution;

    Uint16 PosDeltArrayCnt;
    int16  PosDeltFilterArray[40];
} rotate_s;

enum
{
    START_SET = 0X01,
    GET_DATA,
    TRIGGER_DATA
};


#ifdef ROTATEDRIVER_C
#define ROTATEDRIVER_EXTERN
#else
#define ROTATEDRIVER_EXTERN extern
#endif

ROTATEDRIVER_EXTERN rotate_s rotate_gvar;
ROTATEDRIVER_EXTERN void     rotate_var_init(rotate_s* ROTATE_p, union PARAM_CFG_DATA* ParamH);
ROTATEDRIVER_EXTERN void     GetRotatePos(rotate_s* rotate);
ROTATEDRIVER_EXTERN void     GetRotatePosInit(rotate_s* rotate);
ROTATEDRIVER_EXTERN void     RotateResolution_Init(void);
ROTATEDRIVER_EXTERN int16    PosDirDispose(Uint16 dir, int16 pos);


#define ROTATE_SPEEDCALC(v1, v2)                  \
    v1.count++;                                   \
    v1.pos_sum += v2;                             \
    if (v1.count == v1.count_max)                 \
    {                                             \
        v1.speed   = v1.pos_sum * v1.speed_coffe; \
        v1.speed   = v1.speed * v1.Pos_Max_count; \
        v1.count   = 0;                           \
        v1.pos_sum = 0;                           \
    }

#endif /* DSP28X_ROTATEDRIVER_H_ */
