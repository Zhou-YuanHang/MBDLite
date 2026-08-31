#ifndef APP_VIRTUALSCOPE_C
#define APP_VIRTUALSCOPE_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================


// 内部函数定义
//============================================


//char	m_au8RxBuf[APP_FRAME_LEN_MAX]={0x00, 0x00, 0x00, 0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x80 ,0x7F};
//char	m_au8RxBuf1[APP_FRAME_LEN_MAX1]={0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x00 ,0x80 ,0x7F};

/*上电初始化为VisualScope*/
void vScope_Init(VSCOPE_STRUCT *v)
{
    Uint16 i = 0;

    v->En = 0;
	v->Mode_Now = VLOT_PLUS_MODE;
    v->Mode_Set = VLOT_PLUS_MODE;
    v->prescaler = 3;
    v->skip_cnt = 0;
    for(i=0;i<CH_NUM;i++)
    {
        v->ch_scale[i]  = 0;
        v->ch_sel[i]    = 0;
        v->ch_dat[i]    = 0;
    }
}

/*硬件初始化*/
void vScope_ReInit(VSCOPE_STRUCT *v)
{
    Uint16 i;

    //选择模式
  //  v->Mode_Set = VISUAL_SCOPE_MODE;
	    v->Mode_Set = VLOT_PLUS_MODE;

    //选择通道
 //   v->ch_sel[0] = Param_Cfg_Data.str.vscope_channel_1;
 //   v->ch_sel[1] = Param_Cfg_Data.str.vscope_channel_2;
 //   v->ch_sel[2] = Param_Cfg_Data.str.vscope_channel_3;
 //   v->ch_sel[3] = Param_Cfg_Data.str.vscope_channel_4;
	
    v->ch_sel[0] = 0;
    v->ch_sel[1] = 1;
    v->ch_sel[2] = 2;
    v->ch_sel[3] = 3;
    v->ch_sel[4] = 4;
    v->ch_sel[5] = 5;

    /**设定模式与当前模式一致*/
    if(v->Mode_Now == v->Mode_Set)
    {
        v->En = 1;
        return;
    }

    /**设定模式与当前模式不一致*/
    v->En = 0;

    if( v->Mode_Set == VISUAL_SCOPE_MODE)   //虚拟示波器模式
    {
        for(i=0;i<CH_NUM;i++)
        {
            v->ch_scale[i] = 0;
        }
    }
    else
    {
        for(i=0;i<CH_NUM;i++)
        {
            v->ch_scale[i] = 1;
        }
    }
    v->Mode_Now = v->Mode_Set;
    v->En = 1;
    v->skip_cnt   = 0;
}


//=====================================================================
// 1、选择示波器观测数据
//
//=====================================================================
void vScope_Datalog(Uint16 ch, float32* data_input_ptr, int32 scale)
{
    float   out;

    switch(ch)
    {
    case 0:
        out = current_regen.Iu  ;
        break;
    case 1:
        out = current_regen.Iv ;
        break;
    case 2:
		out = current_regen.Iw ;
        break;
    case 3:
		out = ad_obj.Ia.Digital_Value ;
        break;
    case 4:
		out = ad_obj.Ib.Digital_Value ;
        break;
    case 5:
		out = ad_obj.Ic.Digital_Value ;
        break;
    case 6:
        out = -cro_sat.Fdb ;
        break;
    case 7:
        out = iqmod ;
        break;
    case 8:
        out = crosat_temp12 ;
        break;
    case 9:
        out = sensorless_hfi.crosat_we;
        break;
    case 10:
        out = sensorless_hfi.theta ;
        break;
    case 11:
        out = sensorless_hfi.crosat_theta_tmp * 180 * 0.31831f ;
        break;
    case 12:
        out = sensorless_smo.theta_estPU ;
        break;
    case 13:
        out = sensorless_smo.Valpha_pu ;
        break;
    case 14:
        out = sensorless_smo.Vbeta_pu ;
        break;
    case 15:
        out = sensorless_smo.speed ;
        break;
    case 16:
        out = theta_calc.mTheta ;
        break;
    case 17:
        out = current_ctrl.mId_Fliter ;
        break;
    case 18:
        out = pid_id.Fdb ;
        break;
    case 19:
        out = park.Ds_Filter ;
        break;
    case 20:
        out = park.Ds ;
        break;
    case 21:
        out = pid_iq.Fdb ;
        break;
    case 22:
        out = pid_iq.Out ;
        break;
    case 23:
        out = svpwm.Ualpha ;
        break;
    case 24:
        out = svpwm.Ubeta ;
        break;
    case 25:
        out = park.Qs_Filter ;
        break;
    case 26:
        out = park.Qs ;
        break;
    case 27:
        out = pid_pll.Fdb ;
        break;
    case 28:
        out = pid_pll.Out ;
        break;
    case 29:
        out = svpwm.Ta ;
        break;
    case 30:
        out = svpwm.Tb ;
        break;
    case 31:
        out = svpwm.Tc ;
        break;
    case 32:
        out = 1-enc_angle1.angle_pu;
        break;
    case 33:
        out = ad_obj.Ib.Digital_Value;
        break;
    case 34:
        out = ad_obj.Ic.Digital_Value;
        break;
    case 35:
        out = clark.U_Ia ;
        break;
    case 36:
        out = clark.U_Ib ;
        break;
    case 37:
        out = clark.U_Ic ;
        break;
    case 38:
        out = clark.alpha ;
        break;
    case 39:
        out = clark.beta ;
        break;
    case 40:
        out = theta_calc.mTheta_Cur ;
        break;
    case 41:
        out = theta_calc.mTheta_Vol ;
        break;
    case 42:
        out = sensorless_smo.we2 ;
        break;
    case 43:
        out = speed_calc.Speed_20ms;
        break;
    case 44:
        out = speed_calc.Speed_2ms;
        break;
    case 45:
        out = pid_spd.Ref ;
        break;
    case 46:
        out = pid_spd.Fdb ;
        break;
    case 47:
        out = pid_spd.Out ;
        break;
    case 48:
        out = pid_weakid.Ref ;
        break;
    case 49:
        out = pid_weakid.Fdb ;
        break;
    case 50:
        out = pid_weakid.Out ;
        break;
    case 51:
        //out = weak_id.k1 ;
        out=ad_obj.V_Encoder_Sin.Digital_Value;
        break;
    case 52:
        //out = weak_id.k2 ;
        out = ad_obj.V_Encoder_Cos.Digital_Value ;
        break;
    case 53:
     //   out = weak_id.k3 ;
		out =enc_angle.angle_pu * 4096;
        break;
    case 54:
       // out = weak_id.z ;
		out =enc_angle.cos_pu;
        break;
    case 55:
      //  out = ad_avrg.Vdc;
		out =enc_angle.sin_pu;
        break;
    case 56:
       // out = sensorless_hfi.InjectUalfa ;
        out =enc_angle.rawSpeed_pu;
        break;
    case 57:
        out = sensorless_hfi.InjectUd;
        break;
    case 58:
        out = sensorless_hfi.park.Ds ;
        break;
    case 59:
        out = sensorless_hfi.id_bsf ;
        break;
    case 60:
        out = sensorless_hfi.id_bpf ;
        break;
    case 61:
        out = sensorless_hfi.id_lpf ;
        break;
    case 62:
        out = sensorless_hfi.iq_bpf;
        break;
    case 63:
        out = hfi_pid_id.Out;
        break;
    case 64:
        out = sensorless_hfi.comp_theta;
        break;
    case 65:
        out = sensorless_hfi.park.Qs ;
        break;
    case 66:
        out = sensorless_hfi.iq_bsf ;
        break;
    case 67:
        out = sensorless_hfi.iq_bpf ;
        break;
    case 68:
        out = cro_sat.Fdb;
        break;
    case 69:
        out = cro_sat.Out;
        break;
    case 70:
        out = sensorless_hfi.crosat_theta_tmp;
        break;
    case 71:
        out = sensorless_hfi.crosat_theta;
        break;
    case 72:
        out = sensorless_hfi.crosat_we;
        break;
    case 73:
        out = hfi_smo_switch.theta_r;
        break;
    case 74:
        out = sensorless_hfi.we;
        break;
    case 75:
        out = hfi_smo_switch.theta_r;
        break;
    case 76:
        out = hfi_smo_switch.w_r;
        break;
    case 77:
        out = hfi_smo_switch.w_smo;
        break;
    case 78:
        out = hfi_smo_switch.w_hfi;
        break;
    case 79:
        out = hfi_smo_switch.theta_smo;
        break;
    case 80:
        out = hfi_smo_switch.theta_hfi;
        break;
    case 81:
        out = hfi_smo_switch.state;
        break;
    case 82:
        out = hfi_smo_switch.hfi_flg;
        break;
    case 83:
        out = hfi_smo_switch.smo_flg;
        break;
    case 84:
        out = hfi_smo_switch.switchTime;
        break;
    case 85:
        out = hfi_smo_switch.delta_theta;
        break;
    default:
        out = 0;
        break;
    }
    * data_input_ptr = out;
}


//=====================================================================
// 1、获得CRC16校验码，两字节
// 2、用于与虚拟示波器visual scope 通讯用
//=====================================================================
void CRC16(Uint16 *Array ,Uint16 Len)
{
    Uint16 IX,IY,CRC16;
    CRC16=0xffff;   //set all 1
    for(IX = 0; IX < Len; IX ++)
    {
        CRC16=CRC16 ^ (Array[IX]);
        for(IY = 0; IY < 8; IY++)
        {
            if((CRC16 & 1) != 0)
            {
                CRC16= (CRC16 >> 1) ^ 0xA001;
            }
            else
            {
                CRC16 = CRC16 >> 1;
            }
        }
    }
    Array[8]=CRC16  & 0x00ff;
    Array[9]=(CRC16 & 0xff00)>>8;
}


    Uint16 buff[2][4];
    Uint16  frame_end[4] = {0,0,0x0080,0x007f};
    FloatLongType Volt_Data[6]={0,0,0,0,0,0};


void vScope_Send(VSCOPE_STRUCT *v)
{
    Uint16 i,j;

    Uint16 u16tmp;
    Uint16 Data[10];


    if(!v->En)
    {
        return;
    }

    /*伏特加上位机模式*/
    if(v->Mode_Now == VLOT_PLUS_MODE)
    {
        switch(v->skip_cnt)  //根据计数器分步导入数据至buff
        {
        case 0:
            /*6通道数据采样*/
            for(i=0;i<6;i++)
            {
                vScope_Datalog(v->ch_sel[i], &v->ch_dat[i], v->ch_scale[i]);
            }

            /*数据处理*/
            for(i=0;i<2;i++)
            {
  //              Volt_Data[i].fdata = _IQ15toF(v->ch_dat[i]);
//                buff[i][0] = (Uint16)( Volt_Data[i].ldata & 0x00FF);
//                buff[i][1] = (Uint16)((Volt_Data[i].ldata >> 8)&0x00FF);
 //               buff[i][2] = (Uint16)((Volt_Data[i].ldata >> 16)&0x00FF);
//                buff[i][3] = (Uint16)((Volt_Data[i].ldata >> 24)&0x00FF);

                /*发送CH0,CH1*/
                for(j=0;j<4;j++)
                {
                    // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                    // Scia_Xmit(buff[i][j]);
                    
                }
            }
            break;

        case 1:
            /*数据处理 CH2,ch3*/
            for(i=0;i<2;i++)
            {
 //               Volt_Data[i].fdata = _IQ15toF(v->ch_dat[i+2]);
//                buff[i][0] = (Uint16)( Volt_Data[i].ldata & 0x00FF);
//                buff[i][1] = (Uint16)((Volt_Data[i].ldata >> 8)&0x00FF);
 //               buff[i][2] = (Uint16)((Volt_Data[i].ldata >> 16)&0x00FF);
 //               buff[i][3] = (Uint16)((Volt_Data[i].ldata >> 24)&0x00FF);

                /*发送CH2,CH3*/
                for(j=0;j<4;j++)
                {
                    // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                    // Scia_Xmit(buff[i][j]);
                }
            }
            break;

        case 2:
            /*数据处理 CH4,ch5*/
            for(i=0;i<2;i++)
            {
 //               Volt_Data[i].fdata = _IQ15toF(v->ch_dat[i+4]);
//                buff[i][0] = (Uint16)( Volt_Data[i].ldata & 0x00FF);
//                buff[i][1] = (Uint16)((Volt_Data[i].ldata >> 8)&0x00FF);
//                buff[i][2] = (Uint16)((Volt_Data[i].ldata >> 16)&0x00FF);
 //               buff[i][3] = (Uint16)((Volt_Data[i].ldata >> 24)&0x00FF);

                /*发送CH2,CH3*/
                for(j=0;j<4;j++)
                {
                    // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                    // Scia_Xmit(buff[i][j]);
                }
            }
			// UARTx_Test(UART2);
            /*发送End*/
            for(i=0;i<4;i++)
            {
                // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                // Scia_Xmit(frame_end[i]);
            }

            break;

        default:break;
        }
    }
    else    //虚拟示波器模式
    {
        switch(v->skip_cnt)  //根据计数器分步导入数据至buff
        {
        case 0:
            /*4通道数据采样*/
            for(i=0;i<4;i++)
            {
                vScope_Datalog(v->ch_sel[i], &v->ch_dat[i], v->ch_scale[i]);
            }

            /*Send ch1*/
            u16tmp   = (Uint16)((int16)v->ch_dat[0]);
            Data[0]  = U16LSB(u16tmp);
            Data[1]  = U16MSB(u16tmp);
            for(j = 0; j < 2;  j++)
            {
                // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                // Scia_Xmit(Data[j]);
            }

            /*Send ch2*/
            u16tmp   = (Uint16)((int16)v->ch_dat[1]);
            Data[0]  = U16LSB(u16tmp);
            Data[1]  = U16MSB(u16tmp);
            for(j = 0; j < 2;  j++)
            {
                // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                // Scia_Xmit(Data[j]);
            }
            break;

        case 1:
            /*Send ch3*/
            u16tmp   = (Uint16)((int16)v->ch_dat[2]);
            Data[0]  = U16LSB(u16tmp);
            Data[1]  = U16MSB(u16tmp);
            for(j = 0; j < 2;  j++)
            {
                // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                // Scia_Xmit(Data[j]);
            }

            /*Send ch4*/
            u16tmp   = (Uint16)((int16)v->ch_dat[3]);
            Data[0]  = U16LSB(u16tmp);
            Data[1]  = U16MSB(u16tmp);
            for(j = 0; j < 2;  j++)
            {
                // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                // Scia_Xmit(Data[j]);
            }
            break;

        case 2:
            /*CRC Calc*/
            for(j = 0; j < 4; j ++)
            {
                // get msb and lsb  and send to tx buf
                u16tmp =(Uint16)((int16)(v->ch_dat[j]));
                Data[2 * j]            = U16LSB(u16tmp);
                Data[2 * j + 1]     = U16MSB(u16tmp);
            }
            CRC16(Data,8);// 在Data[8]、Data[9]写入校验码
            // UARTx_Test(UART2);
            /*Send CRC*/
            for(j = 0; j < 2;  j++)
            {
                // while(SciaRegs.SCIFFTX.bit.TXFFST > 3);
                // Scia_Xmit(Data[8+j]);
            }
            break;
        default:break;
        }
    }

    /*分频器*/
    v->skip_cnt++;
    if(v->skip_cnt >= 3)
    {
        v->skip_cnt = 0;
    }
}

__RAM_FUNC void vScope_Send_DMA(VSCOPE_STRUCT *v)
//void vScope_Send_DMA(VSCOPE_STRUCT *v)
{

    Uint16 i=0;//,j=0;
    v->ch_sel[0] = Param_Cfg_Data.str.vscope_channel_1;
    v->ch_sel[1] = Param_Cfg_Data.str.vscope_channel_2;
    v->ch_sel[2] = Param_Cfg_Data.str.vscope_channel_3;
    v->ch_sel[3] = Param_Cfg_Data.str.vscope_channel_4;
    v->ch_sel[4] = 4;
    v->ch_sel[5] = 5;

    /*伏特加上位机模式*/
    if(v->Mode_Now == VLOT_PLUS_MODE)
    {
            /*6通道数据采样*/
            for(i=0;i<6;i++)
            {
                vScope_Datalog(v->ch_sel[i], &v->ch_dat[i], v->ch_scale[i]);
                Volt_Data[i].fdata = (v->ch_dat[i]);
                m_au8RxBuf[i*4]=(Uint16)( Volt_Data[i].ldata & 0x00FF);
                m_au8RxBuf[i*4+1]=(Uint16)((Volt_Data[i].ldata >> 8)&0x00FF);
                m_au8RxBuf[i*4+2]=(Uint16)((Volt_Data[i].ldata >> 16)&0x00FF);
                m_au8RxBuf[i*4+3]=(Uint16)((Volt_Data[i].ldata >> 24)&0x00FF);
            }
//        UsartDmaTra();
		}
}
#endif

