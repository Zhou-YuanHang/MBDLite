#ifndef GPT_PBCFG
#define GPT_PBCFG


#ifdef __cplusplus
extern "C" {
#endif

/*===== 宏定义 =======================*/

#define TMR0_INT_SRC                    (INT_SRC_TMR0_2_CMP_A)
#define TMR0_IRQn                       (INT006_IRQn)
#ifdef  GPT_PBCFG_DEFINE
    #define GPT_PBCFG_EXTERN
#else
    #define GPT_PBCFG_EXTERN  extern
#endif

/*===== 变量定义 =======================*/

/*===== 函数定义 =======================*/
GPT_PBCFG_EXTERN void GPT_PBCfg(void);

#ifdef __cplusplus
}
#endif /* extern "C" */

#endif
		












