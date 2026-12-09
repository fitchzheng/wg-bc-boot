#include "section.h"
#include "bsp_init.h"
#include "bsp_dma.h"
#include "bsp_gpio.h"
#include "bsp_usart.h"

void bsp_init(void)
{
    bsp_gpio_init();
    /* 等待 PA12(SOTPOFF) 拉高后 CAN/RS485 收发器供电建立稳定，再初始化通信外设。 */
    DDL_DelayMS(20UL);
    bsp_usart_init();
    bsp_dma_init();
}

REG_INIT_TP(bsp_init);
