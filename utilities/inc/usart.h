#ifndef _USART_H
#define _USART_H

#include "gd32f4xx.h"

#define BUFFER_SIZE (COUNTOF (tx_buffer))
#define COUNTOF(a)  (sizeof (a) / sizeof (*(a)))

extern uint16_t rx_counter;

#define COMn               1U
#define EVAL_COM0          USART0
#define EVAL_COM0_CLK      RCU_USART0

#define EVAL_COM_GPIO_PORT GPIOA
#define EVAL_COM_GPIO_CLK  RCU_GPIOA
#define EVAL_COM_AF        GPIO_AF_7

#define EVAL_COM0_TX_PIN   GPIO_PIN_9
#define EVAL_COM0_RX_PIN   GPIO_PIN_10

void gd_eval_com_init (uint32_t com);
void usart_sendbuffer (uint8_t *buf, uint16_t Size);

#endif
