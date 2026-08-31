#ifndef APP_PARAMCONFIG_H
#define APP_PARAMCONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#define FLASH 0
#define EEPROM 1
#define FLASH2EEPROM 2
#define PARAM_SOURCE FLASH2EEPROM      //0:FLASH;1:EEPROM;2:FLASH2EEPROM

/*===== 变量定义 =======================*/
struct PARAM_CFG_DATA_STR
{
// 配置表头(7200--7214)
    int16  configue_start;         // 配置帧头1
    int16  soft_version;           // 软件版本号2
    int16  hardware_version;       // 硬件版本号3
    int16  product_version;        // 参数版本4
    int16  configue_valid;         // 配置有效性5
    int16  configue_data;          // 配置时间6
    int16  product_data;           // 生产日期7
    int16  pwm_freq_low;           // PWM开关频率低 8
    int16  pwm_freq_high;          // PWM开关频率高9
    int16  pwm_low_speed;          // PWM开关频率堵转10
    int16  company_code;           // 公司代码11
    int16  command_source;         // 指令源12       0：整车 1：台架   2：模拟量
    int16  antijerk_enable;        // antijerk使能13
    int16  torque_fix_enable;      // 扭矩拟合使能14
    int16  Vehicle_Calibration_flg;// 整车标定模式标志 0：仅整车 1：整车+标定 15
    int16  cool_wind_water_change; // 风冷、水冷选择16

// 硬件匹配参数类---(7215--7241)
    int16  ad_ia_k;                // A相电流计算系数     0.0001 17
    int16  ad_ib_k;                // B相电流计算系数     0.0001 18
    int16  ad_ic_k;                // C相电流计算系数    0.0001 19
    int16  ad_udc_k;               // 母线电压计算系数   0.0001 20
    int16  ad_acc1_k;              // 油门1计算系数   0.000001 21
    int16  ad_acc2_k;              // 油门2计算系数    0.000001   22
    int16  ad_brake_k;             // 刹车计算比例系数 0.000001 23
    int16  ad_p5v_k;               // 5V电压计算比例系数 0.000001   24
    int16  ad_p12v_k;              // 12V电压计算比例系数 0.000001  25
    int16  ad_p15v_k;              // 15V电压计算比例系数 0.000001  26
    int16  ad_Key_k;               // 低压电池计算比例系数0.000001    27
    int16  ad_Von_k;              // 保留 28

    int16  sensor_speed;           // 速度传感器(未用)29
    int16  sensor_motor1;          // 电机温度传感器选择0：传感器无效；1：PTC100/KTY82 30
    int16  sensor_motor2;          // 电机温度传感器选择0：传感器无效；1：PTC100/KTY82 31

    int16  sensor_hs;              // 散热器温度传感器 32
    int16  rotate_dir;             // 旋变方向选择  0：反 1：正 33
    int16  rotate_np;              // 旋变极对数 34
    int16  sample_mode;            // 采样类型  1 AB  3 BC  2 AC 4 ABC  35
    int16  sample_type;            // 采样方式 0 霍尔 1 电阻 36
    int16  nor_isample;            // 电流采样是否取反  0为取反 1为不取反 37
    int16  QEPEn;                  // QEP是否使能  38
    int16  forward_nor;            // 前进转速为负 0 认为前进转速为负 1 认为前进转速为正 39
    int16  slide_enable;           // 滑行能量回收是否使能 40
    int16  hillhold_enable;        // 驻坡功能是否使能 41
    int16  charge_enable;          // 预充是否使能 42

    int16  rotateresolution;       // 编码器分辨率选择：0:12位，1:10位  43
    int16  DrivPowCtrlEn;          // 驱动电源控制是否使能 0：不使能 1 使能 44

// 控制步长类--(7242--7261)
    int16  torqlookup_rpm_step;    // 查表转速步长 45
    int16  torqlookup_torq_step;   // 查表转矩步长 0.01 46
    int16  speed_step_s;           // 速度给定步长(第二段，稍小) 47
    int16  anpcmode;             	 // 三电平模式选择 48
    int16  step_resv2;             // 保留 49
    int16  id_step_1;              // 转矩环ID步长1 id递增步进值 50
    int16  iq_step;                // 转矩环IQ步长 51
    int16  id_step_2;              // 转矩环ID步长2 id递减步进值 52
    int16  vdq_dest;               // Vdq调节目标值  0.001 (永磁机有效) 53
    int16  speed_step_b;           // 速度给定步长1(第一段，稍大)54
    int16  speed_step_change_max;  // 速度变步长切换点 55
    int16  el_torque_cutfreq;      // 电动滤波截止频率 0.01 56
    int16  ge_torque_cutfreq;      // 发电滤波截止频率 0.01 57
    int16  step_resv3;             // 保留 58
    int16  step_resv4;             // 保留 59
    int16  precharge_udc;          // 预充电判断阀值 60
    int16  PWMPrdChgEn;            // 变开关频率使能 61
    int16  vc1_enable;             // 电压环1使能标志 62
    int16  vc2_enable;             // 电压环2使能标志 63
    int16  vc3_enable;             // 电压3环使能 64
    int16  hill_hold_time;         // 大扭矩驻坡时间 65
    int16  smo_start_spd;          // 无位置滑膜算法切换转速值 66

// pi调节类---(7262--7281)
    int16  id_kp;                  // ID的KP值  系数从0.0001改为0.000001 67
    int16  id_ki;                  // ID的KI值  系数从0.001改为0.0001 68
    int16  id_kd;                  // ID的KD值 69
    int16  id_kc;                  // ID的KC值70
    int16  iq_kp;                  // IQ的KP值  系数从0.0001改为0.000001 71
    int16  iq_ki;                  // IQ的KI值  系数从0.001改为0.0001 72
    int16  iq_kd;                  // IQ的KD值73
    int16  iq_kc;                  // IQ的KC值74
    int16  speed_kp;               // 速度的KP值75 0.001
    int16  speed_ki;               // 速度的KI值76 0.0001
    int16  speed_kd;               // 速度的KD值77 0.001
    int16  speed_kc;               // 速度的KC值78 0.0001
    int16  weakid_kp;               // 弱磁计算KP值 79 0.001
    int16  weakid_ki;               // 弱磁计算Ki值 80 0.001
    int16  smo_pll_kp;              // smo pll的Kp值81
    int16  smo_pll_ki;              // smo pll的Ki值82
    int16  hfi_id_kp ;              // 高频注入电流Kp 83
    int16  hfi_id_ki ;              // 高频注入电流Ki 84
    int16  SpdOutType;             // 速度环输出类型 0：转矩 1：电流 85
    int16  pi_resv1;               // 保留0 86

// 系统类=(7282--141)
    int16  motor_tyle;             // 电机类型（0异步、1同步）87
    int16  sys_resv1;              // 保留 88
    int16  res_stator;             // 定子电阻（未用）89
    int16  res_rotor;              // 转子电阻 90
    int16  induc_stator;           // 定子电感（未用）91
    int16  induc_rotor;            // 转子电感 92
    int16  base_cur;               // 额定输出电流 93
    int16  base_udc;               // 基准电压 94
    int16  base_speed;             // 基准速度 95
    int16  base_torque;            // 额定扭矩--- 96
    int16  base_freq;              // 电机基频50hz或100hz 97
    int16  motor_np;               // 电机极对数 98
    int16  power_max;              // 电动峰值功率 99
    int16  power_max_neg;          // 发电峰值功率 100
    int16  id_n;                   // 额定励磁电流 101  0.01
    int16  max_torque;             // 峰值力矩 102
    int16  sys_resv2;              // 保留 103
    int16  max_speed;              // 峰值转速 104
    int16  zero_torque_work_speed;   // 零扭矩开管转速 105
    int16  zero_torque_nowork_speed; // 零扭矩关管转速 106
    int16  iq_max;                 // IQ最大电流 107
    int16  iq_min;                 // IQ最小电流 108
    int16  sys_resv3;              // 保留 109
    int16  ace_pos_fault;          // 旋变或者光编两次采样最大偏差 110
    int16  weak_id_max;            // 弱磁最大电流 111
    int16  weak_id_min;            // 弱磁最小电流 112
    int16  id_n_zc;                // 整车励磁电流 113  0.01
    int16  Is_Max;                 // 峰值电流值 114
    int16  highspd_powerlow_neg;   // 发电限功率  低power 115  //int16  sys_rsv2;        // PWM中断周期寄存器值
    int16  highspd_powerhigh_neg;  // 发电限功率 高power 116  //int16  sys_rsv1;        // 保留
    int16  motor_lsd;              // q轴Lsd(异步)或Ld(同步) 117
    int16  motor_ulsq;             // d轴ulsq(异步)或Lq(同步) 118
    int16  speed_low_limit;        // 堵转保护速度进入限值 119
    int16  low_speed_delay;        // 堵转最大延迟 120
    int16  low_speed_gain;         // 堵转降功率系数斜率 121
    int16  low_speed_coeff;        // 堵转转矩进入系数 122
    int16  speed_max;              // 力矩限制用最大速度   与母线电压平方成正比 123
    int16  speed_out_max;          // 转速环最大输出 0.01 124
    int16  theta_gain;             // 角度补偿最大值 0.001 125
    int16  sys_resv7;              // 保留 126
    int16  sys_resv8;              // 保留 127
    int16  sys_resv9;              // 保留 128
    int16  sys_resv10;             // 保留 129
    int16  sys_resv11;             // 保留 130
    int16  sys_resv12;             // 保留 131
    int16  Rotor_Flux;             // 转子磁链 132
    int16  sys_resv13;             // 保留 133
    int16  sys_resv14;             // 保留 134
    int16  weak_calc_enable;       // 变电压弱磁计算使能 135
    int16  Ud_coeff;               // d轴电感解耦系数 136
    int16  Uq_coeff;               // q轴电感解耦系数 137
    int16  Ue_coeff;               // 反电势解耦系数 138
    int16  pos_init;               // 转子初始位置 139
    int16  sys_resv15;             // 保留 140
    int16  sys_resv16;             // 保留 141
    int16  sys_resv17;             // 保留 142
    int16  current_polar_coordinates; // 电流极坐标使能 143
    int16  motor_ul;               // 电机额定线电压 144
    int16  sys_resv19;             // 保留 145
    int16  sys_resv20;             // 保留 146
    int16  sys_resv21;             // 保留 147
    int16  sys_resv22;             // 保留 148
    int16  sys_resv23;             // 保留 149

// 霍尔零偏设置类(7342-7361)
    int16  ia_up_limt;             // A相传感器最大偏置 150
    int16  ia_down_limt;           // A相传感器最小偏置 151
    int16  ia_def_value;           // A相传感器偏置默认值 152
    int16  ib_up_limt;             // B相传感器最大偏置 153
    int16  ib_down_limt;           // B相感器最小偏置 154
    int16  ib_def_value;           // B相传感器偏置默认值 155
    int16  ic_up_limt;             // C相传感器最大偏置 156
    int16  ic_down_limt;           // C相传感器最小偏置 157
    int16  ic_def_value;           // C相传感器偏置默认值 158
    int16  udc_up_limt;            // 母线电压最大偏置 159
    int16  udc_down_limt;          // 母线电压最小偏置 160
    int16  udc_def_value;          // 母线电压偏置默认值 161
    int16  SinAvg;                  // sin平均值偏置 162
    int16  CosAvg;                  // cos平均值偏置 163
    int16  SinAmp;                  // sin幅值偏置 164
    int16  CosAmp;                  // cos幅值偏置 165
    int16  AvgCnt;                  // 校验次数 166
    int16  stage;                   // 校验状态机 167
    int16  hall_rsv7;              // 保留 168
    int16  hall_rsv8;              // 保留 169

// 降功率设置类(162--181)
    int16  heatsink_limit_start;   // 散热器降功率起始温度 170
    int16  heatsink_limit_stop;    // 散热器降功率终止温度 171
    int16  Tigbt_limit_start;      // IGBT降功率起始温度 172
    int16  Tigbt_limit_stop;       // IGBT降功率终止温度 173
    int16  motor_limit_start;      // 电机降功率起始温度 174
    int16  motor_limit_stop;       // 电机降功率终止温度 175
    int16  speed_limit_start;      // 电机降功率起始速度 176
    int16  speed_limit_stop;       // 电机降功率终止速度 177
    int16  udc_lower_limit_start;  // 60V母线电压低降功率起始电压 178
    int16  udc_lower_limit_stop;   // 60V母线电压低降功率终止电压 179
    int16  udc_up_limit_start;     // 60V母线电压高降功率起始电压 180
    int16  udc_up_limit_stop;      // 60V母线电压高降功率终止电压 181
    int16  udc_lower_limit_start_72V;  // 72V母线电压低降功率起始电压 182
    int16  udc_lower_limit_stop_72V;   // 72V母线电压低降功率终止电压 183
    int16  udc_up_limit_start_72V;     // 72V母线电压高降功率起始电压 184
    int16  udc_up_limit_stop_72V;      // 72V母线电压高降功率终止电压 185
    int16  speed_limit_start_back; // 倒车限速起始速度 186
    int16  speed_limit_stop_back;  // 倒车限速终止速度 187
    int16  ActDischarge_cur;       // 主动放电电流 188
    int16  Iphase_limit_start;     // 相电流降功率起始点 189

// 瞬时值故障点设置类   ---(182--209)
    int16  la_value_default;       // A相瞬时值故障点 190
    int16  lb_value_default;       // B相瞬时值故障点 191
    int16  lc_value_default;       // C相电流瞬时值故障点 192
    int16  fault_set_rsv9;         // 保留 193
    int16  rpm_value_default;      // 转速过大瞬时值故障点 194
    int16  ace_value_default;      // 加速度过大瞬时值故障点 195
    int16  change_rpm;             // pos_delt切换速度点--1 196
    int16  fault_set_rsv0;         // 保留 197
    int16  fault_set_rsv1;         // 保留 198
    int16  fault_set_rsv2;         // 保留 199
    int16  fault_set_rsv3;         // 保留 200
    int16  fault_set_rsv4;         // 保留 201
    int16  fault_set_rsv5;         // 保留 202
    int16  fault_set_rsv6;         // 保留 203
    int16  CtlAutoCarEn;           // 行车控制使能 204
    int16  gear_enable;            // 档位是否有效(0:无效、 1:内部采样、2:CAN下发) 205
    int16  dbox_enable;            // DBOX信号有效 206
    int16  brake_gear_enble;       // 刹车换挡使能 ---1 (0430为统一传统车) 207
    int16  brake_type;             // 刹车类型 0单电压 1单电压+数字 2双电压 3开关量 208
    int16  acceler_type;           // 油门类型 0单电压 1单电压+数字 2双电压 3开关量 209
    int16  forw_gear_rpmH;         // 前进档换挡速度点 210
    int16  back_gear_rpmL;         // 后退档换挡速度点 211
    int16  forw_speed_def;         // 前进挡速度环默认值  --1 212
    int16  back_speed_def;         // 后退挡速度环默认值  --1 213
    int16  v_max_car_acc;          // 最大油门采样电压--0.1 214
    int16  v_min_car_acc;          // 最小油门采样电压 --0.1 215
    int16  acc_default;            // 油门初始值--0.1 216
    int16  brk_depth;              // 刹车深度  --0.01 217

// 有效值故障点设置类(7410--7439)
    int16  rms_fault_set_rsv1;     // 保留 218
    int16  rms_fault_set_rsv2;     // 保留 219
    int16  rms_fault_set_rsv3;     // 保留 220
    int16  rms_fault_set_rsv4;     // 保留 221
    int16  rms_fault_set_rsv5;     // 保留 222
    int16  rms_fault_set_rsv6;     // 保留 223
    int16  rms_fault_set_rsv7;     // 保留 224
    int16  rms_fault_set_rsv8;     // 保留 225
    int16  rms_fault_set_rsv9;     // 保留 226
    int16  rms_fault_set_rsv10;    // 保留 227
    int16  rms_fault_set_rsv11;    // 保留 228
    int16  rms_fault_set_rsv12;    // 保留 229
    int16  rms_fault_set_rsv13;    // 保留 230
    int16  rms_fault_set_rsv14;    // 保留 231
    int16  rms_fault_set_rsv15;    // 保留 232
    int16  rms_fault_set_rsv16;    // 保留 233
    int16  rms_fault_set_rsv17;    // 保留 234
    int16  rms_fault_set_rsv18;    // 保留 235
    int16  rms_fault_set_rsv19;    // 保留 236
    int16  rms_fault_set_rsv20;    // 保留 237
    int16  rms_fault_set_rsv21;    // 保留 238
    int16  rms_fault_set_rsv22;    // 保留 239
    int16  rms_fault_set_rsv23;    // 保留 240
    int16  rms_fault_set_rsv24;    // 保留 241
    int16  rms_fault_set_rsv25;    // 保留 242
    int16  rms_fault_set_rsv26;    // 保留 243
    int16  rms_fault_set_rsv27;    // 保留 244
    int16  rms_fault_set_rsv28;    // 保留 245
    int16  rms_fault_set_rsv29;    // 保留 246
    int16  rms_fault_set_rsv30;    // 保留 247

// 配置命令及状态(7440--7449)
    int16  eeprom_wr_en;           // FRAM数据写使能 248
    int16  eeprom_recover;         // FRAM参数恢复 249
    int16  eeprom_status;          // FRAM读写状态 250
    int16  ram_status;             // RAM数据状态 251
    int16  motor_status;           // 电机运行状态 252
    int16  vscope_channel_1;        // 虚拟示波器通道1 253
    int16  vscope_channel_2;        // 虚拟示波器通道2 254
    int16  vscope_channel_3;        // 虚拟示波器通道3 255
    int16  vscope_channel_4;        // 虚拟示波器通道4 256
    int16  cmd_status_rsv5;        // 保留 257
};


/* 使用共用体的原因时，方便从拷贝数据至RAM中 */
typedef union PARAM_CFG_DATA
{
    struct PARAM_CFG_DATA_STR str;
    Uint16 array[sizeof(struct PARAM_CFG_DATA_STR)/sizeof(int16)];//预留10个状态用于存储FRAM状态
}PARAM_CFG_DATA_T;

typedef union PARAM_CFG_DATA_F2E
{
    Uint16 array16[sizeof(struct PARAM_CFG_DATA_STR)/sizeof(int16)];//预留10个状态用于存储FRAM状态
		Uint8 array8[2 * sizeof(struct PARAM_CFG_DATA_STR)/sizeof(int16)];//预留10个状态用于存储FRAM状态
}PARAM_CFG_DATA_T1;

#ifdef APP_PARAMCONFIG_C
    #define APP_PARAMCONFIG_EXTERN
#else
    #define APP_PARAMCONFIG_EXTERN  extern
#endif

APP_PARAMCONFIG_EXTERN union PARAM_CFG_DATA Param_Cfg_Data;
APP_PARAMCONFIG_EXTERN union PARAM_CFG_DATA_F2E Param_Cfg_Data_F2E;
/*===== 函数定义 =======================*/
APP_PARAMCONFIG_EXTERN void Param_Cfg_Init(void);
APP_PARAMCONFIG_EXTERN void Param_Cfg(Uint16 addr_in,int16 data_in);
APP_PARAMCONFIG_EXTERN void Param_Write_Handle(void);
APP_PARAMCONFIG_EXTERN int16 Get_Param_Cfg_Data_Array(Uint16 addr_temp);
APP_PARAMCONFIG_EXTERN Uint16 Crc_Caculate(Uint16 crc_temp, Uint16 input_data);
APP_PARAMCONFIG_EXTERN void Param_Update(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif


