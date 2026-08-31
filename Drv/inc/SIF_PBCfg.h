#ifndef SIF_PBCFG
#define SIF_PBCFG

#ifdef __cplusplus
extern "C" {
#endif
/*===== 宏定义 =======================*/

#ifdef  SIF_PBCFG_DEFINE
    #define SIF_PBCFG_EXTERN
#else
    #define SIF_PBCFG_EXTERN  extern
#endif

/*===== 函数定义 =======================*/
SIF_PBCFG_EXTERN void SIF_Data_Init(void);
SIF_PBCFG_EXTERN void SIF_Send_InterHandler(void);
#ifdef __cplusplus
}
#endif /* extern "C" */


#endif