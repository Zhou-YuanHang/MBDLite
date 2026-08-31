#ifndef APP_TASK_H
#define APP_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/
#define TORQ_TASK_TS  0.001f //转矩任务执行时间

/*===== 变量定义 =======================*/

#ifdef  APP_TASK_C
#define APP_TASK_EXTERN
#else
#define APP_TASK_EXTERN  extern
#endif

/*===== 函数定义 =======================*/
APP_TASK_EXTERN void Task_1ms_Manage(void);
APP_TASK_EXTERN void Task_2ms_Manage(void);
APP_TASK_EXTERN void Task_10ms_Manage(void);
APP_TASK_EXTERN void Task_50ms_Manage(void);
APP_TASK_EXTERN void Task_100ms_Manage(void);
#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
