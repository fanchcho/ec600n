#ifndef __RS_485_H
#define __RS_485_H

#include "gd32f4xx.h"

#define BAUDRATE       9600 // ²¨ÌØÂÊÄ¬ÈÏ 9600
#define DATANUM        64

#define RS485_PORT     GPIOC
#define RS485_RX_PIN   GPIO_PIN_7
#define RS485_TX_PIN   GPIO_PIN_6

#define RS485_PORT_CLK RCU_GPIOC
#define USART5_CLK     RCU_USART5

#define ELC_COM        USART5

extern uint8_t rs485_rx_buf[DATANUM];
extern uint8_t rs485_tx_buf[DATANUM];

void elc_485_init (void);
void re485_send_data (uint8_t *buf, uint16_t Size);

#endif
