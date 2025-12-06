#include "rs485.h"
#include "ec600n_task.h"
#include "ec600n_tcp.h"
#include "gd32f4xx_gpio.h"
#include "gd32f4xx_usart.h"

/* modbus 数据发送接收缓存区 */
uint8_t rs485_rx_buf[DATANUM] = {0};
uint8_t rs485_tx_buf[DATANUM] = {6, 6, 6, 6, 5, 5, 5, 5};
uint8_t rs485_rx_counter      = 0;

void elc_485_init (void)
{
    /* enable GPIO clock */
    rcu_periph_clock_enable (RS485_PORT_CLK);

    /* enable USART clock */
    rcu_periph_clock_enable (USART5_CLK);

    /* connect port to USARTx_Tx */
    gpio_output_options_set (RS485_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, RS485_TX_PIN);
    gpio_output_options_set (RS485_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, RS485_RX_PIN);

    gpio_mode_set (RS485_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLDOWN, RS485_TX_PIN);
    gpio_mode_set (RS485_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLDOWN, RS485_RX_PIN);

    gpio_mode_set (GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_10);
    gpio_bit_write (GPIOB, GPIO_PIN_10, RESET);

    gpio_af_set (RS485_PORT, GPIO_AF_8, RS485_TX_PIN);
    gpio_af_set (RS485_PORT, GPIO_AF_8, RS485_TX_PIN);

    /* USART configure */
    usart_deinit (ELC_COM);
    usart_baudrate_set (ELC_COM, BAUDRATE);
    usart_stop_bit_set (ELC_COM, USART_STB_1BIT);
    usart_word_length_set (ELC_COM, USART_WL_8BIT);
    usart_receive_config (ELC_COM, USART_RECEIVE_ENABLE);
    usart_transmit_config (ELC_COM, USART_TRANSMIT_ENABLE);
    usart_enable (ELC_COM);

    /* configure USART5 NVIC */
    nvic_irq_enable (USART5_IRQn, 2, 2);
    usart_interrupt_enable (ELC_COM, USART_INT_RBNE);
}

void re485_send_data (uint8_t *buf, uint16_t Size)
{
    uint16_t len = 0;
    for (len = 0; len < Size; len++)
    {
        usart_data_transmit (ELC_COM, buf[len]);
        while (RESET == usart_flag_get (ELC_COM, USART_FLAG_TBE))
            ;
    }
}

void USART5_IRQHandler (void)
{
    //	  if(RESET != usart_interrupt_flag_get(ELC_COM, USART_INT_FLAG_RBNE))
    //		{
    //		    /* receive data */
    //				rs485_rx_buf[rs485_rx_counter++] = usart_data_receive(ELC_COM);
    //		}
    //		if(rs485_rx_counter >= DATANUM)
    //		{
    //			ec600n_transmit_rs485data(ec600n_task_status,rs485_rx_buf);
    //			rs485_rx_counter	=	0;
    //		}
}
