#ifndef APP_FAULTSAVE_C
#define APP_FAULTSAVE_C

// 头文件
//============================================
#include "main.h"

// 代码关联定义
//============================================
//#pragma CODE_SECTION(Data_Record_Interrupt, "ramfuncs");
//#pragma CODE_SECTION(Data_Process_Interrupt, "ramfuncs");


// 内部函数定义
//============================================

/*********************************************************************
 * 功能描述：故障存储数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Fault_Save_Init(FAULT_SAVE_STRUCT * fault_handle)
{
	fault_handle->u16_Can_Fault_Send_Rq = 0;
	fault_handle->u16_Can_Fault_Clr_Rq = 0;
	fault_handle->u16_Eeprom_Read_Rq = 0;
	fault_handle->u16_Fault_Clr_Rq_Flag = 0;
	fault_handle->u16_Eeprom_Clr_Rq = 0;

	fault_handle->u16_Ibus_Over_Fault_Cnt = 0;
	fault_handle->u16_Fou_Fault_Cnt = 0;
	fault_handle->u16_Ia_Over_Fault_Cnt = 0;
	fault_handle->u16_Vbus_Over_Fault_Cnt = 0;
	fault_handle->u16_Vbus_Under_Fault_Cnt = 0;
	fault_handle->u16_Tmotor_Over_Fault_Cnt = 0;
	fault_handle->u16_Tpcu_Over_Fault_Cnt = 0;

	fault_handle->u16_Tigbt_Over_Fault_Cnt = 0;
	fault_handle->u16_Speed_Over_Fault_Cnt = 0;
	fault_handle->u16_Can_Fault_Cnt = 0;
	fault_handle->u16_Ic_Over_Fault_Cnt = 0;
	fault_handle->u16_Ia_Sensor_Fault_Cnt = 0;
	fault_handle->u16_Ic_Sensor_Fault_Cnt = 0;
	fault_handle->u16_Tmotor_Sensor_Fault_Cnt = 0;
	fault_handle->u16_Tpcu_Sensor_Fault_Cnt = 0;

	fault_handle->u16_Position_Sensor_Fault_Cnt = 0;
	fault_handle->u16_Batter_12V_Fault_Cnt = 0;
	fault_handle->u16_Ib_Sensor_Fault_Cnt = 0;
	fault_handle->u16_Fov_Fault_Cnt = 0;
	fault_handle->u16_Fow_Fault_Cnt = 0;
	fault_handle->u16_Ib_Over_Fault_Cnt = 0;
	fault_handle->u16_Tigbt_Sensor_Fault_Cnt = 0;

	fault_handle->inter_record_count = 0;
	fault_handle->task_record_count = 0;

	fault_handle->u16_new_fault_flag = CLEAR;      //新故障标志位
	fault_handle->u16_fram_write = CLEAR;          //FRAM写标志初始为CLEAR
	fault_handle->eeprom_write_flag = CLEAR;
	fault_handle->u16_addr_point = 0;  //故障地址下标 0、1、2、3
	fault_handle->u16_point_value = Eeprom_ReadWord_Continue(FRAM_FAULT_CNT_ADDR); //故障次数值

	fault_handle->interrupt_Fault_old = 0;
	fault_handle->System_Fault_old = 0;
	fault_handle->Diagnose_Fault_old = 0;
}

/*********************************************************************
 * 功能描述：故障存储数据初始化
 * 输入参数：None
 * 输出参数：None
 ********************************************************************/
void Fault_Save_Data_Init(FAULT_SAVE_DATA_T * fault_data_handle)
{
	Uint16 i = 0;

	for(i=0;i<(6+(INTER_RECORD_NUM*22*2)+(TASK_RECORD_NUM*26*2));i++)
	{
		fault_data_handle->all[i] = 0;
	}
}

/****************************************************************************************
 * 功能描述：中断数据实时记录
 * 输入参数：None
 * 输出参数：None
****************************************************************************************/
void Data_Record_Interrupt(void)
{
    Uint16 *ptemp=NULL;

	if(fault_save.inter_record_count < INTER_RECORD_NUM)
	{
	    ptemp = fault_save_data.str.inter_fault_data[fault_save.inter_record_count];
	    fault_save.inter_record_count++;
		if(fault_save.inter_record_count == INTER_RECORD_NUM)
		{
			fault_save.inter_record_count = 0;
		}
	}

	*ptemp++  =  (pid_spd.Ref) + 20000 ;          //转速给定 1
	*ptemp++  =  (pid_spd.Fdb) + 20000 ;          //转速反馈2
	*ptemp++  =  (pid_spd.Out) + 20000 ;          //转速输出3
	*ptemp++  =  (((int64)pid_id.Ref  * 10)) + 20000 ;  	    //id给定4
	*ptemp++  =  (((int64)pid_id.Fdb  * 10)) + 20000 ;  		//id反馈5
	*ptemp++  =  (((int64)pid_iq.Ref * 10)) + 20000 ;  		//iq给定6
	*ptemp++  =  (((int64)pid_iq.Fdb  * 10)) + 20000 ;  		//iq反馈7
	*ptemp++  =  (((int64)pid_id.Out * 1000)) + 20000 ;  	//id环输出 8
	*ptemp++  =  (((int64)pid_iq.Out * 1000)) + 20000 ;  	//iq环输出 9
	*ptemp++  =  (((int64)ipark.Ds * 1000)) + 20000 ;  	    //Vd电压10
	*ptemp++  =  (((int64)ipark.Qs * 1000)) + 20000 ;  	    //vq电压11
	*ptemp++  =  (((int64)vdq_calc.mVdq1 * 1000)) + 20000 ;  //vdq电压12
	*ptemp++  =  (((int64)ad_obj.Ia.Value  * 10)) + 20000;  		//A相电流瞬时值13
	*ptemp++  =  (((int64)ad_obj.Ib.Value  * 10)) + 20000;  		//B相电流瞬时值14
	*ptemp++  =  (((int64)ad_obj.Ic.Value  * 10)) + 20000;  	 	//C相电流瞬时值15
	*ptemp++  =  work_cmd_core.Mode_Cmd + 20000 ;     //电机运行模式16
	*ptemp++  =  ((ad_avrg.P5V * 100)) + 20000; //5V电源信号 17
	*ptemp++  =  (((int64)theta_calc.mTheta * 1000)) + 20000;  //磁链位置角18
	*ptemp++  =  rotate_gvar.PosNew + 20000;	// 转子位置19
	*ptemp++  = (speed_calc.Speed_2ms) + 20000;	//电机转速20
	*ptemp++  = fault_save.u16_point_value + 20000;   // 最新故障点----这个地址不能动21
	*ptemp++  = 0 + 20000;
}

/****************************************************************************************
 * 功能描述：中断数据处理
 * 输入参数：None
 * 输出参数：None
****************************************************************************************/
void Data_Process_Interrupt(void)
{
	if ((CLEAR == fault_save.u16_new_fault_flag) && (calibrate.fault_data_read == 0)\
	&& (calibrate.fault_data_read_allow == 0) && (calibrate.fault_data_clear == 0))
	{
	 	/* 每个中断周期保存一次状态 */
		Data_Record_Interrupt(); // 当前环境状态 写入无序缓存   9.34us---8.3US---5.4us
	}

    if (((CLEAR == fault_save.u16_fram_write) && (CLEAR == fault_save.eeprom_write_flag))
    && (check_self.u16_Over_Flag == 1))														// 上次故障已保存 ,如果上次的故障没有被写入到FRAM中，则新产生的故障不记录
	{
		if(fault_handle.u16_Close_Pwm_Flag == 1)
		{
			fault_save.u16_new_fault_flag = SET; // 有新故障产生
			fault_save.eeprom_write_flag = SET;

			fault_save.interrupt_Fault_old = interrupt_Fault.all;
			fault_save.System_Fault_old = System_Fault.all;
			fault_save.Diagnose_Fault_old = Diagnose_Fault.all;
		}
	}
}

/****************************************************************************************
 * 功能描述：任务数据实时记录
 * 输入参数：None
 * 输出参数：None
****************************************************************************************/
void Data_Record_Task(void)
{
    Uint16 *ptemp=NULL;

	if(fault_save.task_record_count < TASK_RECORD_NUM)
	{
	    ptemp = fault_save_data.str.task_fault_data[fault_save.task_record_count];
	    fault_save.task_record_count++;
		if(fault_save.task_record_count == TASK_RECORD_NUM)
		{
			fault_save.task_record_count=0;
		}
	}

	*ptemp++  =  (ad_avrg.Vdc) + 20000;  				//母线电压1
	*ptemp++  =  (ad_avrg.HalfVdc) + 20000;   		//母线对地电压2
	*ptemp++  =  (ad_avrg.Idc) + 20000;  				//母线电流3
	*ptemp++  =  (ad_avrg.VKey) + 20000;				//低压电池电压4
	*ptemp++  =  ad_avrg.Temp_IGBT + 20000;			//IGBT温度5
	*ptemp++  =  ad_avrg.Temp_Motor_Big + 20000;	//电机温度6
	*ptemp++  =  ad_avrg.Temp_HS + 20000;			//散热器温度7
	*ptemp++  =  ((ad_avrg.Acc1 * 100)) + 20000;      //油门1电压8
	*ptemp++  =  ((ad_avrg.Acc2 * 100)) + 20000;   	//油门2电压9
	*ptemp++  =  ((ad_avrg.Brake * 100)) + 20000;     //刹车电压10
	*ptemp++  =  ((torque_ctrl.f32_Torque_Cmd_Limit*10)) + 20000;    	//限制后扭矩指令11
	*ptemp++  =  ((torque_ctrl.f32_Torque_Cmd_SpeedLoop*10)) + 20000;	//转速环扭矩指令12
	*ptemp++  =  ((torque_ctrl.f32_Torque_Cmd_Filter*10)) + 20000;	//滤波后扭矩指令13
	*ptemp++  =  ((work_cmd_task.Torque_Cmd*10)) + 20000;				//任务扭矩指令14
	*ptemp++  =  (work_cmd_task.Speed_Cmd) + 20000;					//任务转速指令15
	*ptemp++  =  (speed_ctrl.SpeedCmd) + 20000;						//转速环指令16
	*ptemp++  =  (speed_ctrl.SpeedCmdFilter) + 20000;		//转速滤波后指令17
	*ptemp++  =  (speed_calc.Speed_20ms) + 20000;    		//20ms转速值18
	*ptemp++  =  (((int64)work_cmd_task.Isd_Cmd * 10)) + 20000;    	//isd指令值19
	*ptemp++  =  (((int64)work_cmd_task.Isq_Cmd * 10)) + 20000;    	//isq指令值20
	*ptemp++  =  (work_state.u16_Mode_Select) + 20000;    	//工作模式21
	*ptemp++  =  low_speed.mLs_Dep_Flag + 20000;  			//堵转标志22
	*ptemp++  =  0 + 20000;     //保留23
	*ptemp++  =  0 + 20000;    	//保留24
	*ptemp++  =  0 + 20000;    	//保留25
	*ptemp++  =  0 + 20000;     //保留26
}

/****************************************************************************************
 * 功能描述：故障数据拷贝
 * 输入参数：None
 * 输出参数：None
****************************************************************************************/
void Fault_Save_Copy_Ram(void)
{
    Uint16  i=0;
	Uint16  j=0;
	Uint16  temp_data=0;

	for(i=0;i<INTER_RECORD_NUM;i++) // new中的i越大表示数据越新,  0 1 2 表示故障前3点,时间2最新,3表示故障点
	{

		temp_data = (fault_save.inter_record_count + i) % INTER_RECORD_NUM;

        for(j=0;j<22;j++)
		{
        	fault_save_data.str.inter_fault_data_new[i][j]=fault_save_data.str.inter_fault_data[temp_data][j];  //中断中状态量的无序到有序
		}
	}
	for(i=0;i<TASK_RECORD_NUM;i++)
	{
        temp_data = (fault_save.task_record_count + i) % TASK_RECORD_NUM;

        for(j=0;j<26;j++)
		{
        	fault_save_data.str.task_fault_data_new[i][j]=fault_save_data.str.task_fault_data[temp_data][j]; //任务中状态量的无序到有序
		}
	}
}

/****************************************************************************************
 * 功能描述：任务数据处理
 * 输入参数：None
 * 输出参数：None
****************************************************************************************/
void Data_Process_Task(void)
{
	if ((CLEAR == fault_save.u16_new_fault_flag) && (calibrate.fault_data_read == 0)\
	&& (calibrate.fault_data_read_allow == 0) && (calibrate.fault_data_clear == 0))
	{
	 	/* 每个中断周期保存一次状态 */
		Data_Record_Task(); // 当前环境状态 写入无序缓存   9.34us---8.3US---5.4us
	}

	if(SET == fault_save.u16_new_fault_flag)
	{
		Fault_Save_Copy_Ram(); // 将故障状态和前三次的环境状态 拷贝到有序缓存

		fault_save.u16_new_fault_flag = CLEAR;
		fault_save.u16_fram_write = SET;
	}
}

/****************************************************************************************
 * 功能描述：故障数据存储到EEPROM
 * 输入参数：None
 * 输出参数：None
****************************************************************************************/
void Fault_Data_Save_Eeprom(void)
{
	//    Uint16  i=0;
	static  Uint16  u16_num2=0;
	Uint16  temp_addr1=0;
	Uint16  temp_addr2=0;
	Uint16  system_fault_array[2] = {0,0};
	Uint16  Diagnose_fault_array[2] = {0,0};


	if(SET == fault_save.u16_fram_write)  //将故障写入到FRAM中
	{
		fault_save.u16_addr_point = fault_save.u16_point_value % 3;

	    temp_addr1 = FRAM_STA_INTER_FAULT_DATA + (fault_save.u16_addr_point * INTER_RECORD_NUM * INTER_FAULT_DATA_STEP)\
	    		   + (u16_num2 * 10 * INTER_FAULT_DATA_STEP);

	    temp_addr2 = FRAM_STA_TASK_FAULT_DATA + (fault_save.u16_addr_point * TASK_RECORD_NUM * TASK_FAULT_DATA_STEP)\
	    		   + (u16_num2 * TASK_FAULT_DATA_STEP);

		Eeprom_WriteWordArray_Continue(temp_addr1,&fault_save_data.str.inter_fault_data_new[u16_num2*10][0],(INTER_FAULT_DATA_STEP*5));

		Eeprom_WriteWordArray_Continue(temp_addr2,&fault_save_data.str.task_fault_data_new[u16_num2][0],(TASK_FAULT_DATA_STEP/2));

		u16_num2++;

		if(u16_num2 == 4) //4条写完后点数自增并存入FRAM
		{
		     u16_num2 = 0;

		     temp_addr1 = FRAM_STA_FAULT_FLAG + (fault_save.u16_addr_point * FAULT_FLAG_DATA_STEP);
		     Eeprom_WriteWord_Continue(temp_addr1,fault_save.interrupt_Fault_old);

		     temp_addr1 = temp_addr1 + 2;
		     system_fault_array[0] = fault_save.System_Fault_old & 0xFF;
		     system_fault_array[1] = (fault_save.System_Fault_old >> 8) & 0xFF;
		     Eeprom_WriteWordArray_Continue(temp_addr1,system_fault_array,2);

		     temp_addr1 = temp_addr1 + 4;
		     Diagnose_fault_array[0] = fault_save.Diagnose_Fault_old & 0xFF;
		     Diagnose_fault_array[1] = (fault_save.Diagnose_Fault_old >> 8) & 0xFF;
		     Eeprom_WriteWordArray_Continue(temp_addr1,Diagnose_fault_array,2);

		     temp_addr1 = temp_addr1 + 4;
		     Eeprom_WriteWord_Continue(temp_addr1,System_Warn.all);

		     fault_save.u16_point_value++;
             if(fault_save.u16_point_value >= 30000)
		     {
		    	 fault_save.u16_point_value = 0;
		     }

		     Eeprom_WriteWord_Continue(FRAM_FAULT_CNT_ADDR,fault_save.u16_point_value);

			 fault_save.u16_fram_write = CLEAR;  //写完再清标志，防止被中断
		}
	}
}

/*********************************************************************
 * 功能描述：故障数据从EEPROM读取
 * 输入参数：None
 * 输出参数：故障数据
 ********************************************************************/
void Fault_Data_Read(void)
{
	Uint16 u16_num = 0;
	Uint16 address1 = 0;
	Uint16 address2 = 0;
	Uint16 address3 = 0;

	if(calibrate.fault_data_read == 1)
	{
		u16_num = calibrate.fault_group_num - 1;

		address1 = FRAM_STA_FAULT_FLAG + (u16_num * FAULT_FLAG_DATA_STEP);
		address2 = FRAM_STA_INTER_FAULT_DATA + (u16_num * INTER_RECORD_NUM * INTER_FAULT_DATA_STEP);
		address3 = FRAM_STA_TASK_FAULT_DATA + (u16_num * TASK_RECORD_NUM * TASK_FAULT_DATA_STEP);

		Eeprom_ReadWordArray_Continue(address1,&fault_save_data.str.fault_flag_data[0],(FAULT_FLAG_DATA_STEP / 2));
		Eeprom_ReadWordArray_Continue(address2,&fault_save_data.str.inter_fault_data[0][0],(INTER_RECORD_NUM * INTER_FAULT_DATA_STEP / 2));
		Eeprom_ReadWordArray_Continue(address3,&fault_save_data.str.task_fault_data[0][0],(TASK_RECORD_NUM * TASK_FAULT_DATA_STEP / 2));

		calibrate.fault_data_read_allow = 1;
		calibrate.fault_data_read = 0;
	}
}

/*********************************************************************
 * 功能描述：故障数据从EEPROM清除
 * 输入参数：None
 * 输出参数：故障数据
 ********************************************************************/
void Fault_Data_Clear(void)
{
	Uint16 i = 0;
	Uint16 u16_num = 0;
	Uint16 address1 = 0;
	Uint16 address2 = 0;
	Uint16 address3 = 0;

	if((calibrate.fault_data_clear == 1) && (work_state.u16_Igbt_Work_Flag == 0))
	{
		for(i=0;i<FAULT_SAVE_DATA_ALL_NUM;i++)
		{
			if(i < 6)
			{
				fault_save_data.all[i] = 0;
			}
			else
			{
				fault_save_data.all[i] = 20000;
			}
		}

		for(u16_num=0;u16_num<3;u16_num++)
		{
			address1 = FRAM_STA_FAULT_FLAG + (u16_num * FAULT_FLAG_DATA_STEP);
			address2 = FRAM_STA_INTER_FAULT_DATA + (u16_num * INTER_RECORD_NUM * INTER_FAULT_DATA_STEP);
			address3 = FRAM_STA_TASK_FAULT_DATA + (u16_num * TASK_RECORD_NUM * TASK_FAULT_DATA_STEP);

			Eeprom_WriteWordArray_Continue(address1,&fault_save_data.str.fault_flag_data[0],(FAULT_FLAG_DATA_STEP / 2));
			Eeprom_WriteWordArray_Continue(address2,&fault_save_data.str.inter_fault_data[0][0],(INTER_RECORD_NUM * INTER_FAULT_DATA_STEP / 2));
			Eeprom_WriteWordArray_Continue(address3,&fault_save_data.str.task_fault_data[0][0],(TASK_RECORD_NUM * TASK_FAULT_DATA_STEP / 2));
		}

		Eeprom_WriteWord_Continue(FRAM_FAULT_CNT_ADDR,0);
		fault_save.u16_point_value = 0;

		calibrate.fault_data_clear = 0;
	}
}

#endif

