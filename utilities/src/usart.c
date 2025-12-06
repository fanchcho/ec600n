#include "usart.h"
#include "ec600n_task.h"

uint8_t            tx_buffer[32] = {0};
uint8_t            rx_buffer[BUFFER_SIZE];
uint16_t           tx_counter = 0, rx_counter = 0;
uint32_t           nbr_data_to_read = BUFFER_SIZE, nbr_data_to_send = BUFFER_SIZE;
volatile ErrStatus transfer_status = ERROR;

static rcu_periph_enum COM_CLK[COMn]    = {EVAL_COM0_CLK};
static uint32_t        COM_TX_PIN[COMn] = {EVAL_COM0_TX_PIN};
static uint32_t        COM_RX_PIN[COMn] = {EVAL_COM0_RX_PIN};

/*!
    \brief      configure COM port
    \param[in]  COM: COM on the board
      \arg        EVAL_COM1: COM1 on the board
    \param[out] none
    \retval     none
*/
void gd_eval_com_init (uint32_t com)
{
    /* enable GPIO clock */
    uint32_t COM_ID;
    if (EVAL_COM0 == com)
    {
        COM_ID = 0U;
    }

    rcu_periph_clock_enable (EVAL_COM_GPIO_CLK);

    /* enable USART clock */
    rcu_periph_clock_enable (COM_CLK[COM_ID]);

    /* connect port to USARTx_Tx */
    gpio_af_set (EVAL_COM_GPIO_PORT, EVAL_COM_AF, COM_TX_PIN[COM_ID]);

    /* connect port to USARTx_Rx */
    gpio_af_set (EVAL_COM_GPIO_PORT, EVAL_COM_AF, COM_RX_PIN[COM_ID]);

    /* configure USART Tx as alternate function push-pull */
    gpio_mode_set (EVAL_COM_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, COM_TX_PIN[COM_ID]);
    gpio_output_options_set (EVAL_COM_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_200MHZ, COM_TX_PIN[COM_ID]);

    /* configure USART Rx as alternate function push-pull */
    gpio_mode_set (EVAL_COM_GPIO_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, COM_RX_PIN[COM_ID]);
    gpio_output_options_set (EVAL_COM_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_200MHZ, COM_RX_PIN[COM_ID]);

    /* USART configure */
    usart_deinit (com);
    usart_baudrate_set (com, 115200);
    usart_receive_config (com, USART_RECEIVE_ENABLE);
    usart_transmit_config (com, USART_TRANSMIT_ENABLE);
    usart_enable (com);

    nvic_irq_enable (USART0_IRQn, 0, 0);
    usart_interrupt_enable (EVAL_COM0, USART_INT_RBNE);
}

void usart_sendbuffer (uint8_t *buf, uint16_t Size)
{
    uint16_t len = 0;
    rx_counter   = 0;
    for (len = 0; len < Size; len++)
    {
        usart_data_transmit (EVAL_COM0, buf[len]);
        while (RESET == usart_flag_get (EVAL_COM0, USART_FLAG_TBE))
            ;
    }
}

void USART0_IRQHandler (void)
{
    if (RESET != usart_interrupt_flag_get (EVAL_COM0, USART_INT_FLAG_RBNE))
    {
        if (rx_counter < MAXDATASIZE)
        {
            g_ec600n_module.ec600n_data_rx[rx_counter++] = usart_data_receive (EVAL_COM0);
        }
        else
        {
            rx_counter = 0;
        }
    }
}
