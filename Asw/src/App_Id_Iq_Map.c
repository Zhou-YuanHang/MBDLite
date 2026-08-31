#ifndef	APP_ID_IQ_MAP_C
#define	APP_ID_IQ_MAP_C

// 头文件
//============================================
#include "main.h"
#include "App_Id_Iq_Table.h"
#include "App_Cogging_Torque_Table.h"

// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：dq电流数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Idq_Map_Init(DQ_MAP_STRUTE * dq_map_handle)
{
	dq_map_handle->u16_Speed_Step			= Param_Cfg_Data.str.torqlookup_rpm_step;
	dq_map_handle->u16_Torque_Step			= 0.01f * Param_Cfg_Data.str.torqlookup_torq_step;

	dq_map_handle->f32_Table_Speed			= 0;
	dq_map_handle->u16_Base_Speed			= Param_Cfg_Data.str.base_speed;
	dq_map_handle->u16_Max_Speed			= Param_Cfg_Data.str.speed_max;
	dq_map_handle->u16_Max_Torque			= Param_Cfg_Data.str.max_torque *0.1;

	dq_map_handle->lowspd_flag				= TRUE;

	dq_map_handle->f32_Id_Ref				= 0;
	dq_map_handle->f32_Iq_Ref				= 0;
	dq_map_handle->f32_Id_Ref_Cal			= 0;
	dq_map_handle->f32_Iq_Ref_Cal			= 0;
	dq_map_handle->f32_Id_Ref_Last			= 0;
	dq_map_handle->f32_Iq_Ref_Last			= 0;

    dq_map_handle->f32_Isd_Max       = Param_Cfg_Data.str.weak_id_min;
    dq_map_handle->f32_Isd_Min       = (-1*Param_Cfg_Data.str.weak_id_max);
    dq_map_handle->mIsq_Neg_Out      = Param_Cfg_Data.str.iq_min;
    dq_map_handle->mIsq_Pos_Out      = Param_Cfg_Data.str.iq_max;
    dq_map_handle->f32_Is_Max        = Param_Cfg_Data.str.Is_Max;   //相电流最大值
}

/*********************************************************************
 * 功能描述：dq电流表查询
 * 输入参数：查表转速，查表扭矩
 * 输出参数：isd，isq
 ********************************************************************/
void Isd_Isq_Map(void)
{
	int16 tor_flag= 1 ;//转矩正负标识 1:正转矩   -1：负转矩
    int16 spd_flag= 1 ;//速度方向标识 1:正转速   -1：负转速

    int16 tmp_x   = 0 ;
    int16 tmp_y   = 0 ;

    int16 index_s = 0 ;  //转速数组下标
    int16 index_t = 0 ;  //转矩数组下标

    float torq_coeff = 0 ;//考虑到int16 最大为32767

    float tmp_gain_iq   = 0 ;  //异步同步电机iq中间变量
    float tmp_offset_iq = 0 ;

    float tmp_gain_id   = 0 ;  //同步电机id中间变量
    float tmp_offset_id = 0 ;

    float tmp_iq1 = 0 ;   //异步电机
    float tmp_iq2 = 0 ;

    float tmp_id1 = 0 ;   //同步电机
    float tmp_id2 = 0 ;

    float tmp_iq  = 0 ;
    float tmp_id  = 0 ;   //同步机异步机

    float tmp_power=0;

    float  Current_Table_Speed      = 0;
    float Torque_Cmd				 = 0.0f;

    float Cogging_Speed      = 0;
    Uint16  u16_cogging_index = 0;
    float  f32_cogging_front = 0;
    float  f32_cogging_behind = 0;
    float  f32_cogging_torque = 0;
    idq_map.u16_Max_Torque = Param_Cfg_Data.str.max_torque * 0.1;

    idq_map.f32_Table_Speed = speed_calc.Speed_Table;
    tmp_power = (idq_map.f32_Table_Speed * torque_ctrl.f32_Torque_Cmd_Filter);

    if((idq_map.f32_Table_Speed < (10)) && (idq_map.f32_Table_Speed > (-10)))//低速避免转速检测不准
    {
    	idq_map.lowspd_flag = TRUE ;  // 低速
    }
    else if((idq_map.f32_Table_Speed > (20)) || (idq_map.f32_Table_Speed < (-20)))
    {
    	idq_map.lowspd_flag = FALSE ;
	}

	if(idq_map.lowspd_flag == TRUE)
	{
    	tmp_power = (10) ;
    }

    // asm("      NOP");

    if(idq_map.f32_Table_Speed < 0)//转速为负
    {
    	Current_Table_Speed = -(idq_map.f32_Table_Speed) ;
        spd_flag = -1 ;
    }
    else
    {
    	Current_Table_Speed = idq_map.f32_Table_Speed ;
    }

    if(Current_Table_Speed > idq_map.u16_Max_Speed)  //转速限制
    {
    	Current_Table_Speed = idq_map.u16_Max_Speed ;
    }

    if(torque_ctrl.f32_Torque_Cmd_Filter < 0)
    {
    	tor_flag = -1;
    	Torque_Cmd = -(torque_ctrl.f32_Torque_Cmd_Filter) ;
    }
    else
    {
    	Torque_Cmd = torque_ctrl.f32_Torque_Cmd_Filter ;
    }

    if(Torque_Cmd > idq_map.u16_Max_Torque)  //转矩限制
    {
    	Torque_Cmd = idq_map.u16_Max_Torque ;
    }

    torq_coeff = 0.1; //表格存储的电流单位是0.1A

	if(Current_Table_Speed > (10))
	{
		Current_Table_Speed = Current_Table_Speed - (10);
	}
	else
	{
		Current_Table_Speed = 0;
	}
	index_s = (int16)((Current_Table_Speed)/(idq_map.u16_Speed_Step)) ; //转速数组下标计算

	if(index_s >= RPM_CELL)
	{
		index_s = RPM_CELL - 1 ;
	}
	else if(index_s <= 0)
	{
		index_s = 0;
	}

	index_t = (int16)((Torque_Cmd)/(idq_map.u16_Torque_Step));  //转矩数组下标计算

	if(index_t >= TOR_CELL)
	{
		index_t = TOR_CELL - 1 ;
	}
	else if(index_t <= 0)
	{
		index_t = 0 ;
	}

	if(index_t < (TOR_CELL-1))
	{
		tmp_y = index_t + 1 ;
	}
	else
	{
		tmp_y = index_t ;
		index_t-- ;
	}

	tmp_x = index_s - 1 ;
	if(index_s == 0)
	{
		tmp_x = 0 ;
	}

	if(tmp_power < 0)   //发电状态
	{
		//iq计算
		tmp_gain_iq   = ((torq_coeff * (ge_table[0][index_s][tmp_y] - ge_table[0][index_s][index_t])) / (idq_map.u16_Torque_Step)) ;
		tmp_offset_iq = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_iq);
		tmp_iq1    = (torq_coeff * ge_table[0][index_s][index_t] + tmp_offset_iq) ;
		//id计算
		tmp_gain_id   = ((torq_coeff * (ge_table[1][index_s][tmp_y] - ge_table[1][index_s][index_t])) / (idq_map.u16_Torque_Step)) ;
		tmp_offset_id = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_id);
		tmp_id1    = (torq_coeff * ge_table[1][index_s][index_t] + tmp_offset_id) ;

		//iq计算
    tmp_gain_iq   = ((torq_coeff * (ge_table[0][tmp_x][tmp_y] - ge_table[0][tmp_x][index_t])) / (idq_map.u16_Torque_Step)) ;
    tmp_offset_iq = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_iq);
    tmp_iq2    = (torq_coeff * ge_table[0][tmp_x][index_t] + tmp_offset_iq) ;

		tmp_gain_iq = ((tmp_iq1 - tmp_iq2) / (idq_map.u16_Speed_Step));
		tmp_iq   = tmp_iq2 + ((Current_Table_Speed - (idq_map.u16_Speed_Step) * (index_s)) * tmp_gain_iq);
		//id计算
		tmp_gain_id   = ((torq_coeff * (ge_table[1][tmp_x][tmp_y] - ge_table[1][tmp_x][index_t])) / (idq_map.u16_Torque_Step)) ;
		tmp_offset_id = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_id);
		tmp_id2    = (torq_coeff * ge_table[1][tmp_x][index_t] + tmp_offset_id) ;

		tmp_gain_id = ((tmp_id1 - tmp_id2) / (idq_map.u16_Speed_Step));
		tmp_id   = tmp_id2 + ((Current_Table_Speed - (idq_map.u16_Speed_Step) * (index_s)) * tmp_gain_id);

		Cogging_Speed = speed_calc.Speed_20ms_ABS;
		u16_cogging_index = (Uint16)(Cogging_Speed / (TRQ_COGGING_STEP));

		f32_cogging_front = torq_coeff * Torque_Cogging_Table[u16_cogging_index];
		f32_cogging_behind = torq_coeff * Torque_Cogging_Table[u16_cogging_index + 1U];

		f32_cogging_torque = (f32_cogging_front + (((f32_cogging_behind - f32_cogging_front) * (Cogging_Speed - ((TRQ_COGGING_STEP) * u16_cogging_index))) / TRQ_COGGING_STEP));
		tmp_iq = tmp_iq - f32_cogging_torque;

	}
	else    //电动状态
	{
        //iq计算
        tmp_gain_iq   = ((torq_coeff * (el_table[0][index_s][tmp_y] - el_table[0][index_s][index_t])) / (idq_map.u16_Torque_Step)) ;
        tmp_offset_iq = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_iq);
        tmp_iq1    = (torq_coeff * el_table[0][index_s][index_t] + tmp_offset_iq) ;
        //id计算
        tmp_gain_id   = ((torq_coeff * (el_table[1][index_s][tmp_y] - el_table[1][index_s][index_t])) / (idq_map.u16_Torque_Step)) ;
        tmp_offset_id = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_id);
        tmp_id1    = (torq_coeff * el_table[1][index_s][index_t] + tmp_offset_id) ;

        //iq计算
        tmp_gain_iq   = ((torq_coeff * (el_table[0][tmp_x][tmp_y] - el_table[0][tmp_x][index_t])) / (idq_map.u16_Torque_Step)) ;
        tmp_offset_iq = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t)) * tmp_gain_iq);
        tmp_iq2    = (torq_coeff * el_table[0][tmp_x][index_t] + tmp_offset_iq) ;

        tmp_gain_iq = ((tmp_iq1 - tmp_iq2) / (idq_map.u16_Speed_Step));
        tmp_iq   = tmp_iq2 + ((Current_Table_Speed - (idq_map.u16_Speed_Step) * (index_s)) * tmp_gain_iq);
        //id计算
        tmp_gain_id   = ((torq_coeff * (el_table[1][tmp_x][tmp_y] - el_table[1][tmp_x][index_t])) / (idq_map.u16_Torque_Step)) ;
        tmp_offset_id = ((Torque_Cmd - (idq_map.u16_Torque_Step * index_t))* tmp_gain_id);
        tmp_id2    = (torq_coeff * el_table[1][tmp_x][index_t] + tmp_offset_id) ;

        tmp_gain_id = ((tmp_id1 - tmp_id2) / (idq_map.u16_Speed_Step));
        tmp_id   = tmp_id2 + ((Current_Table_Speed - (idq_map.u16_Speed_Step) * (index_s)) * +tmp_gain_id);
	}
	//如果弱磁电流取反 去磁
	tmp_id = -(tmp_id);


	if(idq_map.lowspd_flag == TRUE)//低速测速不准，都查电动表，如果转矩为正，则iq为正
	{

		tmp_iq = tmp_iq * tor_flag;

		if(tmp_power >= 0)//电动
		{
			UP16LIMIT(tmp_iq ,idq_map.mIsq_Pos_Out,(-idq_map.mIsq_Pos_Out));
		}
		else  // 发电
		{
			UP16LIMIT(tmp_iq ,idq_map.mIsq_Neg_Out,(-idq_map.mIsq_Neg_Out));
		}
	}
	else    //高速测速准确，转矩零点根据转速对iq电流进行正负处理
	{
		if(tmp_power >= 0)//电动
		{
			//速度为负(转速为负，转矩为0，查电动表，将电动的iq取反作为当前零扭矩值，但是正负转速零扭矩iq相差较大时，不能解决高速零扭矩偏差的问题)

			tmp_iq = tmp_iq * spd_flag;  //速度为负 转矩电流为正负
			UP16LIMIT(tmp_iq ,idq_map.mIsq_Pos_Out,(-idq_map.mIsq_Pos_Out));
		}
		else  // 发电
		{
			tmp_iq = tmp_iq * (-spd_flag);   //速度为负 转矩电流为正
			UP16LIMIT(tmp_iq ,idq_map.mIsq_Neg_Out,(-idq_map.mIsq_Neg_Out));
		}
	}

	UP16LIMIT(tmp_id ,idq_map.f32_Isd_Max,idq_map.f32_Isd_Min);

	idq_map.f32_Iq_Ref  = tmp_iq ;
	idq_map.f32_Id_Ref  = tmp_id ;
}

/*********************************************************************
 * 功能描述：dq电流表查表转速计算
 * 输入参数：转速，电压
 * 输出参数：查表转速
 ********************************************************************/
void Map_Spd_Calc(void)
{	 
	float32 Map_Speed = 0;
	float32 Max_Speed = 0;
	float32 Min_Speed = 0;
	//Uint16 Vol_Coefficient_Value = 0;

	Max_Speed = (Param_Cfg_Data.str.speed_max);
	Min_Speed = -Max_Speed;

	if(Param_Cfg_Data.str.weak_calc_enable == 1)
	{
		Map_Speed = ((speed_calc.Speed_20ms * Param_Cfg_Data.str.base_udc) / ad_avrg.Vdc);
	}
	else
	{
		Map_Speed = speed_calc.Speed_20ms;
	}

	if (Map_Speed > Max_Speed)
	{
		Map_Speed = Max_Speed;
	}
	else if (Map_Speed < Min_Speed)
	{
		Map_Speed = Min_Speed;
	}

	speed_calc.Speed_Table = Map_Speed;
}


#endif




