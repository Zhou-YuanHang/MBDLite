#ifndef ROTATEDRIVER_C
#define ROTATEDRIVER_C

// #include "F28x_RotateDriver.h"
// #include "F28x_CommonDriver.h"
#include "main.h"
// 代码关联定义
//============================================
// #pragma CODE_SECTION(GetRotatePos,"ramfuncs");


extern float Pwm_Period;        // 中断周期


void RotateResolution_Init(void)
{
    // 这里定死为12位
    if (ROTATE_12Bit == Param_Cfg_Data.str.rotateresolution)
    {
        rotate_gvar.rotate_resolution.Rotate_Bits = 12;
    }
    else if (ROTATE_10Bit == Param_Cfg_Data.str.rotateresolution)
    {
        rotate_gvar.rotate_resolution.Rotate_Bits = 10;
    }
    else
    {
        rotate_gvar.rotate_resolution.Rotate_Bits = 12;
    }
    rotate_gvar.rotate_resolution.Rotate_Max_Pos    = (1 << rotate_gvar.rotate_resolution.Rotate_Bits);
    rotate_gvar.rotate_resolution.Rotate_Max_Border = (rotate_gvar.rotate_resolution.Rotate_Max_Pos >> 2);
    rotate_gvar.rotate_resolution.Spi_Data_Shit     = (16 - rotate_gvar.rotate_resolution.Rotate_Bits);
}

//---------------------------旋变读取角度值处理
static inline int16 PosLimit(int16 pos)
{
    // 这里就是很正常的防止角度超限
    int16 tmpPos = 0;

    if (pos > rotate_gvar.rotate_resolution.Rotate_Max_Pos)
    {
        tmpPos = pos - rotate_gvar.rotate_resolution.Rotate_Max_Pos;
    }
    else
    {
        if (pos < 0)
        {
            tmpPos = pos + rotate_gvar.rotate_resolution.Rotate_Max_Pos;
        }
        else
        {
            tmpPos = pos;
        }
    }
    return tmpPos;
}


// 方向矫正
int16 PosDirDispose(Uint16 dir, int16 pos)
{
    // 根据电机的正反装来控制角度增长方向
    int16 tmpPos = 0;

    if (dir)
    {
        tmpPos = pos;
    }
    else
    {
        tmpPos = rotate_gvar.rotate_resolution.Rotate_Max_Pos - pos;
    }
    return tmpPos;
}

// 跳变沿处PosDelt处理
static inline void GetRotatePosDelt(rotate_s* rotate)
{

    rotate->PosDelt = rotate->PosNew - rotate->PosOld;

    if (rotate->PosDelt > rotate->rotate_resolution.Rotate_Max_Border)
    {
        rotate->PosDelt = rotate->PosDelt - rotate->rotate_resolution.Rotate_Max_Pos;
    }

    if (rotate->PosDelt < (-rotate->rotate_resolution.Rotate_Max_Border))
    {

        rotate->PosDelt = rotate->PosDelt + rotate->rotate_resolution.Rotate_Max_Pos;
    }
}

// 读取初始位置，初始化完成以后
void GetRotatePosInit(rotate_s* rotate)
{
    Uint16 i          = 0;
    int32  PosInitSum = 0;
    if (TESTBED == Param_Cfg_Data.str.command_source)        // 台架模式
    {
        rotate->PosInit = 0;        // GetMcbspSpidata();
    }
    else
    {
        for (i = 0; i < 16; i++)
        {
            // PosInitSum += GetMcbspSpidata();
        }
        rotate->PosInit = PosInitSum >> 4;
    }
}

// 旋变对象的变量初始化
void rotate_var_init(rotate_s* ROTATE_p, union PARAM_CFG_DATA* ParamH)
{
    // 转速计算系数与开关频率关联
    Uint16 i = 0;

    ROTATE_p->PosDeltOld = 0;
    ROTATE_p->PosDelt    = 0;
    ROTATE_p->aceCalc    = 0;        // 计时5个周期开始计算加速度

    ROTATE_p->RotateDir = ParamH->str.rotate_dir;        // 旋变方向
    ROTATE_p->PosAce    = 0;
    ROTATE_p->PosInit   = 0;
    ROTATE_p->PosStart  = 0;
    ROTATE_p->PosNew    = 0;

    ROTATE_p->PosNew = enc_angle.angle;        // GetMcbspSpidata();
    ROTATE_p->PosNew = PosDirDispose(ROTATE_p->RotateDir, ROTATE_p->PosNew);

    ROTATE_p->PosOld = ROTATE_p->PosNew;

    ROTATE_p->Resolver_PosNew = 0;

    ROTATE_p->PosDeltArrayCnt = 0;
    for (i = 0; i < 40; i++)
    {
        ROTATE_p->PosDeltFilterArray[i] = 0;
    }

    ROTATE_p->Status = START_SET;

    ROTATE_p->set_aglefg = 0;
    ROTATE_p->set_angle  = 0;

    ROTATE_p->PosAce_max = ParamH->str.ace_pos_fault;        // 最大加速度 15
}

// 数据读取过程
__RAM_FUNC void GetRotatePos(rotate_s* rotate)
// void GetRotatePos(rotate_s *rotate)
{
    switch (rotate->Status)
    {
    case START_SET:
        // if(TRUE == eqep.QEPEn)//数据读取可选择QEP读取，也可选择McbSpb读取
        //{
        // EQEP_getpos(&eqep);//读取QEP寄存器
        // EQEP_getZPos(&eqep);//读取Z脉冲锁存的寄存器值
        // rotate->PosStart= eqep.PosNew;
        //}
        // else
        //{
        rotate->Resolver_PosNew = enc_angle.angle;        // GetMcbspSpidata();
        rotate->PosStart        = rotate->Resolver_PosNew;
        //}
        rotate->PosStart = PosDirDispose(rotate->RotateDir, rotate->PosStart);
        rotate->PosNew   = rotate->PosStart;
        rotate->PosOld   = rotate->PosNew;
        rotate->Status   = GET_DATA;
        break;

    case GET_DATA:
        rotate->PosOld = rotate->PosNew;
        // if(TRUE == eqep.QEPEn)//数据读取可选择QEP读取，也可选择McbSpb读取
        //{
        // EQEP_getpos(&eqep);//读取QEP寄存器
        // EQEP_getZPos(&eqep);//读取Z脉冲锁存的寄存器值
        // rotate->PosNew = eqep.PosNew;
        //}
        // else
        //{
        rotate->Resolver_PosNew = enc_angle.angle;        // GetMcbspSpidata();
        rotate->PosNew          = rotate->Resolver_PosNew;
        //}	//数据读取可选择QEP读取，也可选择McbSpb读取
        rotate->PosNew = PosDirDispose(rotate->RotateDir, rotate->PosNew);        // 方向处理
        rotate->PosNew = PosLimit(rotate->PosNew);

        rotate->PosDeltOld = rotate->PosDelt;

        if (TRUE == rotate_gvar.set_aglefg)        // 假角度设定
        {
            rotate->PosDelt = rotate->set_angle;
        }
        else
        {
            GetRotatePosDelt(rotate);
        }

        if (rotate->aceCalc < ACE_CACL_DELAY)        // 上电延迟5个周期开始计算
        {
            rotate->aceCalc++;
        }
        else
        {
            rotate->PosAce = rotate->PosDelt - rotate->PosDeltOld;
        }

        rotate->Status = GET_DATA;
        break;

    default:
        rotate->Status = START_SET;
        break;
    }
    return;
}

#endif
