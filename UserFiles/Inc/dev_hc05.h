#ifndef __DEV_HC05_H__
#define __DEV_HC05_H__

#include "main.h"
#include "bsp_uart.h"
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef struct{
    UartInstance_s *Uart_Instance;
}Hc05_t;

void hc05Init(Hc05_t* hc05);
void hc05Transmit(Hc05_t* hc05, float vx, float vy, float vw);

#ifdef __cplusplus
}
#endif

#endif
