#ifndef APP_PARAM_CFG_DEFINE_H
#define APP_PARAM_CFG_DEFINE_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define SOFTVERSION 12  //软件版本

/*===== 表格定义 =======================*/
const Uint16 Param_Cfg_Data_Init[WORD_NUM_PARA_CONFIG] = 
{
    /**********************基本运行信息*********************/
    360,       // 配置帧头                                          1 Param_Cfg_Data.str.configue_start
    12,        // 软件版本号                                        2 Param_Cfg_Data.str.soft_version
    1,         // 硬件版本号                                        3 Param_Cfg_Data.str.hardware_version
    12,        // 参数版本                                          4 Param_Cfg_Data.str.product_version
    0,         // 配置有效性                                        5 Param_Cfg_Data.str.configue_valid
    0,         // 配置时间                                          6 Param_Cfg_Data.str.configue_data
    0,         // 生产日期                                          7 Param_Cfg_Data.str.product_data
	8000,     // PWM开关频率低                            					8 Param_Cfg_Data.str.pwm_freq_low
	8000,     // PWM开关频率高                            					9 Param_Cfg_Data.str.pwm_freq_high
	8000,      // PWM开关频率堵转                         					10 Param_Cfg_Data.str.pwm_low_speed
    0,         // 公司代码                                					11 Param_Cfg_Data.str.company_code
    2,         // 指令源   0：整车 1：台架  2：模拟量     					12 Param_Cfg_Data.str.command_source
    0,         // antijerk使能                            				 	13 Param_Cfg_Data.str.antijerk_enable
    0,         // 扭矩拟合使能                                     	14 Param_Cfg_Data.str.torque_fix_enable
    1,	     // 整车标定模式标志 0：仅整车 1：整车+标定   					15 Param_Cfg_Data.str.Vehicle_Calibration_flg
    1,         // 风冷、水冷选择    0：水冷；1：风冷               	16 Param_Cfg_Data.str.cool_wind_water_change

    /**********************硬件匹配参数*********************/
    19094,//29000      // A相电流计算系数     0.00001         			17 Param_Cfg_Data.str.ad_ia_k
    19094,//29000      // B相电流计算系数     0.00001        				18 Param_Cfg_Data.str.ad_ib_k
    19094,//29000      // C相电流计算系数    0.00001         				19 Param_Cfg_Data.str.ad_ic_k
    4606,      // 母线电压计算系数   0.00001              		20 Param_Cfg_Data.str.ad_udc_k
    1221,      // 油门1计算系数   0.000001                       		21 Param_Cfg_Data.str.ad_acc1_k
    1221,      // 油门2计算系数    0.000001                      		22 Param_Cfg_Data.str.ad_acc2_k
    1221,      // 刹车计算比例系数 0.000001                      		23 Param_Cfg_Data.str.ad_brake_k
    1282,      // 5V电压计算比例系数 0.000001                    		24 Param_Cfg_Data.str.ad_p5v_k
    4394,      // 12V电压计算比例系数 0.000001                   		25 Param_Cfg_Data.str.ad_p12v_k
    4394,      // 15V电压计算比例系数 0.000001                   		26 Param_Cfg_Data.str.ad_p15v_k
    4606,      // 电门锁计算比例系数0.000001                    		27 Param_Cfg_Data.str.ad_Key_k
    1445,         // 中性点电压参数系数0.000001                     28 Param_Cfg_Data.str.ad_Von_k
    1,         // 速度传感器(0未用)                              		29 Param_Cfg_Data.str.sensor_speed
    0,         // 电机温度传感器选择0：传感器无效；1：PTC100/KTY82  30 Param_Cfg_Data.str.sensor_motor1
    0,         // 电机温度传感器选择0：传感器无效；1：PTC100/KTY82  31 Param_Cfg_Data.str.sensor_motor2
    0,         // 散热器温度传感器                                	32 Param_Cfg_Data.str.sensor_hs
    1,         // 旋变方向选择  0：反 1：正                       	33 Param_Cfg_Data.str.rotate_dir
    4,         // 旋变极对数                                      	34 Param_Cfg_Data.str.rotate_np
    4,         // 采样类型  1 AB  3 BC  2 AC  4 ABC                 35 Param_Cfg_Data.str.sample_mode
    1,         // 采样方式 0 霍尔 1 电阻                            36 Param_Cfg_Data.str.sample_type
    1,         // 电流采样是否取反  0为取反 1为不取反               37 Param_Cfg_Data.str.nor_isample
    0,         // QEP是否使能                                       38 Param_Cfg_Data.str.QEPEn
    0,         // 前进转速为负 0 认为前进转速为负 1 认为前进转速为正39 Param_Cfg_Data.str.forward_nor
    0,         // 滑行能量回收是否使能                              40 Param_Cfg_Data.str.slide_enable
    1,         // 驻坡功能是否使能                                  41 Param_Cfg_Data.str.hillhold_enable
    1,         // 预充是否使能                                      42 Param_Cfg_Data.str.charge_enable
    0,         // 编码器分辨率选择：0:12位，1:10位                  43 Param_Cfg_Data.str.rotateresolution
    0,         // 驱动电源控制是否使能 0：不使能 1 使能             44 Param_Cfg_Data.str.DrivPowCtrlEn

    /**********************控制步长*********************/
    400,       // 查表转速步长               									45 Param_Cfg_Data.str.torqlookup_rpm_step
    20,       // 查表转矩步长 0.01                          	46 Param_Cfg_Data.str.torqlookup_torq_step
    4,         // 速度给定步长(第二段，稍小)          				47 Param_Cfg_Data.str.speed_step_s
    2,         // 三电平模式选择                              48 Param_Cfg_Data.str.anpcmode
    0,         // 保留                                   			49 Param_Cfg_Data.str.step_resv2
    100,       // 转矩环ID步长1 id递增步进值       					  50 Param_Cfg_Data.str.id_step_1
    1000,      // 转矩环IQ步长                          			51 Param_Cfg_Data.str.iq_step
    3000,     // 转矩环ID步长2 id递减步进值            				52 Param_Cfg_Data.str.id_step_2
    950,      // Vdq调节目标值  0.001 (永磁机有效)       			53 Param_Cfg_Data.str.vdq_dest
    10,        // 速度给定步长1(第一段，稍大)          				54 Param_Cfg_Data.str.speed_step_b
    20,        // 速度变步长切换点                      			55 Param_Cfg_Data.str.speed_step_change_max
    50,        // 电动滤波截止频率 0.01                       56 Param_Cfg_Data.str.el_torque_cutfreq
    32,        // 发电滤波截止频率 0.01                       57 Param_Cfg_Data.str.ge_torque_cutfreq
    0,         // 保留                                   			58 Param_Cfg_Data.str.step_resv3
    0,         // 保留                                   			59 Param_Cfg_Data.str.step_resv4
    25,         // 预充电判断阈值                         		60 Param_Cfg_Data.str.precharge_udc
    1,         // 变开关频率使能                         61 Param_Cfg_Data.str.PWMPrdChgEn
    0,         // 电压环1使能标志                        62 Param_Cfg_Data.str.vc1_enable
    0,         // 电压环2使能标志                        63 Param_Cfg_Data.str.vc2_enable
    0,         // 电压3环使能                            64 Param_Cfg_Data.str.vc3_enable
    2500,      // 大扭矩驻坡时间   2ms *2500 = 5s        65 Param_Cfg_Data.str.hill_hold_time
    150,        // 无位置滑膜算法切换转速值              66 Param_Cfg_Data.str.smo_start_spd

    /**********************PI调节参数*********************/
    1000,      // ID的KP值  系数从0.001                      67 Param_Cfg_Data.str.id_kp
	100,        // ID的KI值                                   68 Param_Cfg_Data.str.id_ki
    0,         // ID的KD值                                69 Param_Cfg_Data.str.id_kd
    20,        // ID的KC值                                70 Param_Cfg_Data.str.id_kc
    1500,      // IQ的KP值  系数从0.001                   71 Param_Cfg_Data.str.iq_kp
    100,       // IQ的KI值  系数从0.001                   72 Param_Cfg_Data.str.iq_ki
    0,         // IQ的KD值                                73 Param_Cfg_Data.str.iq_kd
    20,        // IQ的KC值                                74 Param_Cfg_Data.str.iq_kc
    5,      // 速度的KP值 0.001                      75 Param_Cfg_Data.str.speed_kp
    2,//1,        // 速度的KI值 0.0001                    76 Param_Cfg_Data.str.speed_ki
    0,         // 速度的KD值 0.001                        77 Param_Cfg_Data.str.speed_kd
    20,        // 速度的KC值 0.0001                       78 Param_Cfg_Data.str.speed_kc
    300,       // 弱磁计算KP值                         		79 Param_Cfg_Data.str.weakid_ki
    50,        // 弱磁计算KI值                           80 Param_Cfg_Data.str.weakid_ki
    750,//1500,// smo pll的Kp值 0.001                        81 Param_Cfg_Data.str.smo_pll_kp
    100,//30,  // smo pll的Ki值                         82 Param_Cfg_Data.str.smo_pll_ki
    100,       // 高频注入电流Kp                         83 Param_Cfg_Data.str.hfi_id_kp
    20,       	// 高频注入电流Ki                        84 Param_Cfg_Data.str.hfi_id_ki
    0,         // 速度环输出类型 0：转矩 1：电流          85 Param_Cfg_Data.str.SpdOutType
    0,         // 保留0                                 86 Param_Cfg_Data.str.pi_resv1

    /**********************系统参数*********************/
    1,         // 电机类型(0异步、1同步)                    87 Param_Cfg_Data.str.motor_tyle
    0,         // 保留                                   88 Param_Cfg_Data.str.sys_resv1
    9400,      // 定子电阻0.00001                          89 Param_Cfg_Data.str.res_stator
    3500,      // 转子电阻0.00001                        	90 Param_Cfg_Data.str.res_rotor
    644,       // 定子电感(未用)                          91 Param_Cfg_Data.str.induc_stator
    644,       // 转子电感                                	92 Param_Cfg_Data.str.induc_rotor
    50,        // 额定输出电流                            	93 Param_Cfg_Data.str.base_cur
    55,       // 基准电压                                 	94 Param_Cfg_Data.str.base_udc
    3000,      // 基准速度                               	95 Param_Cfg_Data.str.base_speed
    13,         // 额定扭矩   0.01                       	96 Param_Cfg_Data.str.base_torque
    150,        // 电机基频50hz或100hz                    97 Param_Cfg_Data.str.base_freq
    4,         // 电机极对数                             	98 Param_Cfg_Data.str.motor_np
    30,         // 电动峰值功率                            	99 Param_Cfg_Data.str.power_max
    30,         // 发电峰值功率                             	100 Param_Cfg_Data.str.power_max_neg
    4000,         // 额定励磁电流       0.01              	101 Param_Cfg_Data.str.id_n
    137,        // 峰值力矩                                	102 Param_Cfg_Data.str.max_torque
    0,         // 保留                                   103 Param_Cfg_Data.str.sys_resv2
    8800,     // 峰值转速    实际转速  闭环 查表 角度补偿  	104 Param_Cfg_Data.str.max_speed
    100,      // 零扭矩开管转速                      		105 Param_Cfg_Data.str.zero_torque_work_speed
    80,       // 零扭矩关管转速                         106 Param_Cfg_Data.str.zero_torque_nowork_speed
    450,       // IQ最大电流                            107 Param_Cfg_Data.str.iq_max
    450,       // IQ最小电流                           	108 Param_Cfg_Data.str.iq_min
    0,         // 保留                                  109 Param_Cfg_Data.str.sys_resv3
    160,       // 旋变或者光编两次采样最大偏差          110 Param_Cfg_Data.str.ace_pos_fault
    450,       // 弱磁最大电流                          111 Param_Cfg_Data.str.weak_id_max
    0,         // 弱磁最小电流                          112 Param_Cfg_Data.str.weak_id_min
    4000,       // 整车励磁电流      0.01               113 Param_Cfg_Data.str.id_n_zc
    500,       // 峰值电流值                            114 Param_Cfg_Data.str.Is_Max
    10,        // 发电限功率 低power                    115 Param_Cfg_Data.str.highspd_powerlow_neg
    10,        // 发电限功率 高power                    116 Param_Cfg_Data.str.highspd_powerhigh_neg
    80,        // q轴Lsd(异步)或Ld(同步)  0.00001       117 Param_Cfg_Data.str.motor_lsd
    120,       // d轴ulsq(异步)或Lq(同步)   0.00001     118 Param_Cfg_Data.str.motor_ulsq
    10,        // 堵转保护速度进入限值                  119 Param_Cfg_Data.str.speed_low_limit
    150,      // 堵转最大延迟                          120 Param_Cfg_Data.str.low_speed_delay
    500,      // 堵转降功率系数斜率                     121 Param_Cfg_Data.str.low_speed_gain
    400,       // 堵转转矩进入系数                      122 Param_Cfg_Data.str.low_speed_coeff
    8400,     // 力矩限制用最大速度   与母线电压平方成正比 123 Param_Cfg_Data.str.speed_max
    35,        // 转速环输出最大值 0.01                  124 Param_Cfg_Data.str.speed_out_max
    0,         // 角度补偿最大值 0.001                   125 Param_Cfg_Data.str.theta_gain
    0,         // 窄脉冲补偿是否使能                     126 Param_Cfg_Data.str.NarrowCompEn
    0,         // 保留                                   127 Param_Cfg_Data.str.sys_resv8
    0,         // 保留                                   128 Param_Cfg_Data.str.sys_resv9
    0,         // 保留                                   129 Param_Cfg_Data.str.sys_resv10
    0,         // 保留                                   130 Param_Cfg_Data.str.sys_resv11
    0,         // 保留                                   131 Param_Cfg_Data.str.sys_resv12
    937,      // 转子磁链                                132 Param_Cfg_Data.str.Rotor_Flux
    0,         // 保留                                   133 Param_Cfg_Data.str.sys_resv13
    0,         // 保留                                   134 Param_Cfg_Data.str.sys_resv14
    1,         // 变电压弱磁计算使能                     135 Param_Cfg_Data.str.weak_calc_enable
    0,         // d轴电感解耦系数                        136 Param_Cfg_Data.str.Ud_coeff
    0,         // q轴电感解耦系数                        137 Param_Cfg_Data.str.Uq_coeff
    0,         // 反电势解耦系数                         138 Param_Cfg_Data.str.Ue_coeff
    1480,      // 转子初始位置                      		 139 Param_Cfg_Data.str.pos_init
    0,         // 保留                                   140 Param_Cfg_Data.str.sys_resv15
    0,         // 保留                                   141 Param_Cfg_Data.str.sys_resv16
    0,         // 保留                                   142 Param_Cfg_Data.str.sys_resv17
    0,         // 电流极坐标使能                         143 Param_Cfg_Data.str.current_polar_coordinates
    34,        // 电机额定线电压                         144 Param_Cfg_Data.str.motor_ul
    0,         // 保留                                   145 Param_Cfg_Data.str.sys_resv19
    0,         // 保留                                   146 Param_Cfg_Data.str.sys_resv20
    0,         // 保留                                   147 Param_Cfg_Data.str.sys_resv21
    0,         // 保留                                   148 Param_Cfg_Data.str.sys_resv22
    0,         // 保留                                   149 Param_Cfg_Data.str.sys_resv23

    /**********************霍尔零偏设置*********************/
    2150,      // A相传感器最大偏置                             150 Param_Cfg_Data.str.ia_up_limt
    1950,      // A相传感器最小偏置                             151 Param_Cfg_Data.str.ia_down_limt
    2048,      // A相传感器偏置默认值                         152 Param_Cfg_Data.str.ia_def_value
    2150,      // B相传感器最大偏置                             153 Param_Cfg_Data.str.ib_up_limt
    1950,      // B相感器最小偏置                                 154 Param_Cfg_Data.str.ib_down_limt
    2048,      // B相传感器偏置默认值                         155 Param_Cfg_Data.str.ib_def_value
    2150,      // C相传感器最大偏置                             156 Param_Cfg_Data.str.ic_up_limt
    1950,      // C相传感器最小偏置                            157 Param_Cfg_Data.str.ic_down_limt
    2048,      // C相传感器偏置默认值                         158 Param_Cfg_Data.str.ic_def_value
    20,        // 母线电压最大偏置                                159 Param_Cfg_Data.str.udc_up_limt
    0,         // 母线电压最小偏置                               160 Param_Cfg_Data.str.udc_down_limt
    0,         // 母线电压偏置默认值                           161 Param_Cfg_Data.str.udc_def_value
    20530,     // sin平均值偏置0.1f                            162 Param_Cfg_Data.str.SinAvg
    20630,     // cos平均值偏置0.1f                             163 Param_Cfg_Data.str.CosAvg
    12935,     // sin幅值偏置0.1f                               164 Param_Cfg_Data.str.SinAmp
    12935,     // cos幅值偏置0.1f                               165 Param_Cfg_Data.str.CosAmp
    8000,      // 校验次数                                      166 Param_Cfg_Data.str.AvgCnt
    0,         // 电涡流传感器标定状态机                         167 Param_Cfg_Data.str.stage
    0,         // 保留                                          168 Param_Cfg_Data.str.hall_rsv5
    0,         // 保留                                          169 Param_Cfg_Data.str.hall_rsv6

    /**********************限功率设置*********************/
    85,        // 散热器降功率起始温度                       170 Param_Cfg_Data.str.heatsink_limit_start
    95,        // 散热器降功率终止温度                       171 Param_Cfg_Data.str.heatsink_limit_stop
    85,        // IGBT降功率起始温度                        172 Param_Cfg_Data.str.Tigbt_limit_start
    95,        // IGBT降功率终止温度                         173 Param_Cfg_Data.str.Tigbt_limit_stop
    140,       // 电机降功率起始温度                           174 Param_Cfg_Data.str.motor_limit_start
    160,       // 电机降功率终止温度                           175 Param_Cfg_Data.str.motor_limit_stop
    8600,      // 电机降功率起始速度                            176 Param_Cfg_Data.str.speed_limit_start
    9000,      // 电机降功率终止速度                             177 Param_Cfg_Data.str.speed_limit_stop
    54,       // 60V母线电压低降功率起始电压                 178 Param_Cfg_Data.str.udc_lower_limit_start
    52,       // 60V母线电压低降功率终止电压                 179 Param_Cfg_Data.str.udc_lower_limit_stop
    76,       // 60V母线电压高降功率起始电压                180 Param_Cfg_Data.str.udc_up_limit_start
    78,       // 60V母线电压高降功率终止电压                 181 Param_Cfg_Data.str.udc_up_limit_stop
    65,         // 72V母线电压低降功率起始电压                182 Param_Cfg_Data.str.udc_lower_limit_start_72V
    63,         // 72V母线电压低降功率终止电压                183 Param_Cfg_Data.str.udc_lower_limit_stop_72V
    91,         // 72V母线电压高降功率起始电压                184 Param_Cfg_Data.str.udc_up_limit_start_72V
    93,         // 72V母线电压高降功率终止电压                185 Param_Cfg_Data.str.udc_up_limit_stop_72V
    3000,      // 倒车限速起始速度                               186 Param_Cfg_Data.str.speed_limit_start_back
    3500,     // 倒车限速终止速度                              187 Param_Cfg_Data.str.speed_limit_stop_back
    150,       // 主动放电电流       0.01                      188 Param_Cfg_Data.str.ActDischarge_cur
    720,       // 相电流降功率起始点                           189 Param_Cfg_Data.str.Iphase_limit_start
    /**********************瞬时故障点设置*********************/
    600,       // A相瞬时值故障点                                                                 190 Param_Cfg_Data.str.la_value_default
    600,       // B相瞬时值故障点                                                                  191 Param_Cfg_Data.str.lb_value_default
    600,       // C相电流瞬时值故障点                                                         192 Param_Cfg_Data.str.lc_value_default
    0,         // 保留                                                                                       193 Param_Cfg_Data.str.fault_set_rsv9
    210,       // 转速过大瞬时值故障点                                                         194 Param_Cfg_Data.str.rpm_value_default
    50,        // 加速度过大瞬时值故障点                                                      195 Param_Cfg_Data.str.ace_value_default
    100,       // pos_delt切换速度点                                                      	196 Param_Cfg_Data.str.change_rpm
    0,     			//保留                                                         							197 Param_Cfg_Data.str.fault_set_rsv0
    0,     			// 保留                                                         						198 Param_Cfg_Data.str.fault_set_rsv1
    0,     			// 保留                                                         						199 Param_Cfg_Data.str.fault_set_rsv2
    0,     			// 保留                                              	          						200 Param_Cfg_Data.str.fault_set_rsv3
    0,      		// 保留                                                             	      201 Param_Cfg_Data.str.AvgCnt
    0,         // 保留                                        	          									202 Param_Cfg_Data.str.fault_set_rsv5
    0,         // 保留                                                            	        203 Param_Cfg_Data.str.fault_set_rsv6
    0,         // 行车控制使能                                                    	        204 Param_Cfg_Data.str.CtlAutoCarEn
    0,         // 档位是否有效(0:无效、 1:内部采样、2:CAN下发) 															205 Param_Cfg_Data.str.gear_enable
    0,         // DBOX信号有效                                              								206 Param_Cfg_Data.str.dbox_enable
    0,         // 刹车换挡使能 (0430为统一传统车)            																207 Param_Cfg_Data.str.brake_gear_enble
    0,         // 刹车类型 0单电压 1单电压+数字 2双电压 3开关量          										208 Param_Cfg_Data.str.brake_type
    0,         // 油门类型 0单电压 1单电压+数字 2双电压 3开关量          										209 Param_Cfg_Data.str.acceler_type
    0,         // 前进档换挡速度点                                                          210 Param_Cfg_Data.str.forw_gear_rpmH
    0,         // 后退档换挡速度点                   	211 Param_Cfg_Data.str.back_gear_rpmL
    0,         // 前进挡速度环默认值                  	212 Param_Cfg_Data.str.forw_speed_def
    0,         // 后退挡速度环默认值                 	213 Param_Cfg_Data.str.back_speed_def
    0,         // 最大油门采样电压               		 214 Param_Cfg_Data.str.v_max_car_acc
    0,         // 最小油门采样电压                    	215 Param_Cfg_Data.str.v_min_car_acc
    0,         // 油门初始值                         	216 Param_Cfg_Data.str.acc_default
    0,         // 刹车深度                          	217 Param_Cfg_Data.str.brk_depth

    /**********************有效故障点设置*********************/
    0,          // 保留                              218 Param_Cfg_Data.str.rms_fault_set_rsv1
    0,          // 保留                              219 Param_Cfg_Data.str.rms_fault_set_rsv2
    0,          // 保留                              220 Param_Cfg_Data.str.rms_fault_set_rsv3
    0,          // 保留                              221 Param_Cfg_Data.str.rms_fault_set_rsv4
    0,          // 保留                              222 Param_Cfg_Data.str.rms_fault_set_rsv5
    0,          // 保留                              223 Param_Cfg_Data.str.rms_fault_set_rsv6
    0,          // 保留                              224 Param_Cfg_Data.str.rms_fault_set_rsv7
    0,          // 保留                              225 Param_Cfg_Data.str.rms_fault_set_rsv8
    0,          // 保留                              226 Param_Cfg_Data.str.rms_fault_set_rsv9
    0,          // 保留                              227 Param_Cfg_Data.str.rms_fault_set_rsv10
    0,          // 保留                              228 Param_Cfg_Data.str.rms_fault_set_rsv11
    0,          // 保留                              229 Param_Cfg_Data.str.rms_fault_set_rsv12
    0,          // 保留                              230 Param_Cfg_Data.str.rms_fault_set_rsv13
    0,          // 保留                              231 Param_Cfg_Data.str.rms_fault_set_rsv14
    0,          // 保留                              232 Param_Cfg_Data.str.rms_fault_set_rsv15
    0,          // 保留                              233 Param_Cfg_Data.str.rms_fault_set_rsv16
    0,          // 保留                              234 Param_Cfg_Data.str.rms_fault_set_rsv17
    0,          // 保留                              235 Param_Cfg_Data.str.rms_fault_set_rsv18
    0,          // 保留                              236 Param_Cfg_Data.str.rms_fault_set_rsv19
    0,          // 保留                              237 Param_Cfg_Data.str.rms_fault_set_rsv20
    0,          // 保留                              238 Param_Cfg_Data.str.rms_fault_set_rsv21
    0,          // 保留                              239 Param_Cfg_Data.str.rms_fault_set_rsv22
    0,          // 保留                              240 Param_Cfg_Data.str.rms_fault_set_rsv23
    0,          // 保留                              241 Param_Cfg_Data.str.rms_fault_set_rsv24
    0,          // 保留                              242 Param_Cfg_Data.str.rms_fault_set_rsv25
    0,          // 保留                              243 Param_Cfg_Data.str.rms_fault_set_rsv26
    0,          // 保留                              244 Param_Cfg_Data.str.rms_fault_set_rsv27
    0,          // 保留                              245 Param_Cfg_Data.str.rms_fault_set_rsv28
    10,          // 保留                              246 Param_Cfg_Data.str.rms_fault_set_rsv29
    0,          // 保留                              247 Param_Cfg_Data.str.rms_fault_set_rsv30

    /**********************配置命令及状态*********************/
    0,         // FRAM数据写使能                     248 Param_Cfg_Data.str.eeprom_wr_en
    0,         // FRAM参数恢复                       249 Param_Cfg_Data.str.eeprom_recover
    0,         // FRAM读写状态                       250 Param_Cfg_Data.str.eeprom_status
    0,         // RAM数据状态                                                             251 Param_Cfg_Data.str.ram_status
    0,         // 电机运行状态                                                              252 Param_Cfg_Data.str.motor_status
    0,         // 保留                                                                             253 Param_Cfg_Data.str.vscope_channel_1
    1,         // 保留                                                                             254 Param_Cfg_Data.str.vscope_channel_2
    2,         // 保留                                                                             255 Param_Cfg_Data.str.vscope_channel_3
    3,         // 保留                                                                             256 Param_Cfg_Data.str.vscope_channel_4
    0          // 保留                                                                             257 Param_Cfg_Data.str.cmd_status_rsv5
};

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif


