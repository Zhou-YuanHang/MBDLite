
#include "main.h"

#define  PINNUM   10


#define GETVALUE(pinnum)   (GPIO_ReadInputPins(portcfg[pinnum].Port,portcfg[pinnum].Pin))

#define SETVALUE(pinnum,pindir)  (GPIO_SetPins(portcfg[pinnum].Port,portcfg[pinnum].Pin))

#define CLEARVALUE(pinnum,pindir)  (GPIO_ResetPins(portcfg[pinnum].Port,portcfg[pinnum].Pin))

#define TOGGLEVALUE(pinnum)  (GPIO_TogglePins(portcfg[pinnum].Port,portcfg[pinnum].Pin))


extern void PortInit(void);
extern void IoModeSwitch(void);