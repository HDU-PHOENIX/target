#include "dev_hc05.h"
#include "cmsis_os.h"
#include <stdio.h>

extern osSemaphoreId bluetoothSemHandle;

static void hc05DecodeCallback(UartInstance_s* instance)
{
    Hc05_t* hc05 = (Hc05_t*)instance->id;
    if(instance->rx_buff[0] == 0xA5){
    }
}

static void hc05TxCallback(UartInstance_s* instance)
{
    osSemaphoreRelease(bluetoothSemHandle);
}

void hc05Init(Hc05_t* hc05)
{
    UartInitConfig_s config = {
        .uart_handle = &huart6,
        .id = hc05,
        .uart_module_callback = hc05DecodeCallback,
        .uart_module_tx_callback = hc05TxCallback,
        .rx_len = 6,
        .mode = UART_DMA_MODE,
    };
    hc05->Uart_Instance = Uart_Register(&config);
    hc05->Uart_Instance->tx_len = 15;
    hc05->Uart_Instance->tx_buff[0] = 0xA5;
    hc05->Uart_Instance->tx_buff[14] = 0x5A;
}

void hc05Transmit(Hc05_t* hc05, float vx, float vy, float vw)
{
    float data[3] = {vx, vy, vw};
    memcpy(hc05->Uart_Instance->tx_buff + 1, data, sizeof(data));
    uint8_t sum=0;
    for(uint8_t i=1; i<=12; i++){
        sum += hc05->Uart_Instance->tx_buff[i];
    }
    hc05->Uart_Instance->tx_buff[13] = sum; // 校验位
    HAL_UART_Transmit_DMA(hc05->Uart_Instance->uart_handle, hc05->Uart_Instance->tx_buff, hc05->Uart_Instance->tx_len);
}
