#include "can.h"
#include "ec600n_task.h"
#include "ec600n_tcp.h"
#include "global.h"
#include <string.h>

extern ec600n_module_TypeDef g_ec600n_module;
/*  定义can发送\接收 数据缓存  */
can_receive_message_struct  can_receive_data;
can_trasnmit_message_struct transmit_message;

CanData_TypeDef CanDataImportant;
SqQueue         CanQueueImportant;

void elc_can_gpio_config (void)
{
    /* RUN CAN CLOCK  */
    rcu_periph_clock_enable (RCU_CAN0);
    rcu_periph_clock_enable (ELC_CAN_CLOCK);
    rcu_periph_clock_enable (ELC_PORT_CLOCK);

    /* Rx  */
    gpio_output_options_set (CAN_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, CAN_RX_PIN); // 推挽
    gpio_mode_set (CAN_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, CAN_RX_PIN);               // 浮空输入
    gpio_af_set (CAN_PORT, ELC_CAN_AF, CAN_RX_PIN);
    /* Tx */
    gpio_output_options_set (CAN_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, CAN_TX_PIN); // 推挽
    gpio_mode_set (CAN_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, CAN_TX_PIN);               // 浮空
    gpio_af_set (CAN_PORT, ELC_CAN_AF, CAN_TX_PIN);
}

void elc_can_init (void)
{
    can_parameter_struct        can_parameter;
    can_filter_parameter_struct can_filter_parameter;

    can_struct_para_init (CAN_INIT_STRUCT, &can_parameter);
    can_struct_para_init (CAN_FILTER_STRUCT, &can_filter_parameter);
    /* initialize CAN register */
    can_deinit (ELC_CAN);
    /* initialize CAN parameters */
    can_parameter.time_triggered        = DISABLE;
    can_parameter.auto_bus_off_recovery = DISABLE;
    can_parameter.auto_wake_up          = DISABLE;
    can_parameter.no_auto_retrans       = DISABLE;
    can_parameter.rec_fifo_overwrite    = DISABLE;
    can_parameter.trans_fifo_order      = DISABLE;
    can_parameter.working_mode          = CAN_NORMAL_MODE;
    can_parameter.resync_jump_width     = CAN_BT_SJW_1TQ;
    can_parameter.time_segment_1        = CAN_BT_BS1_10TQ;
    can_parameter.time_segment_2        = CAN_BT_BS2_2TQ;

#if CAN_BAUDRATE == 500
    can_parameter.prescaler = 10; // 500k

#elif CAN_BAUDRATE == 250
    can_parameter.prescaler = 12; // 250k
#else
#error "please select list can baudrate in private defines in main.c "
#endif
    /* initialize CAN */
    can_init (ELC_CAN, &can_parameter);

    /* CAN1 filter number */
    can_filter_parameter.filter_number      = 14;
    can_filter_parameter.filter_mode        = CAN_FILTERMODE_MASK;
    can_filter_parameter.filter_bits        = CAN_FILTERBITS_32BIT;
    can_filter_parameter.filter_list_high   = 0x0000; // 3-31 bit EXT ID
    can_filter_parameter.filter_list_low    = 0x0000;
    can_filter_parameter.filter_mask_high   = 0x0000;
    can_filter_parameter.filter_mask_low    = 0x0000;
    can_filter_parameter.filter_fifo_number = CAN_FIFO1;
    can_filter_parameter.filter_enable      = ENABLE;

    can_filter_init (&can_filter_parameter);

    nvic_irq_enable (CAN1_RX1_IRQn, 2, 2);             //  CAN1 RX1 interrupt
    can_interrupt_enable (ELC_CAN, CAN_INTEN_RFNEIE1); // FIFO-0 邮箱接收
}

void can_net_config (void)
{
    elc_can_gpio_config();
    elc_can_init();
}

/* CAN1 中断处理  */
void CAN1_RX1_IRQHandler (void)
{
    /* check the receive message */
    can_message_receive (ELC_CAN, CAN_FIFO1, &can_receive_data);

    memcpy (CanDataImportant.buf, can_receive_data.rx_data, can_receive_data.rx_dlen);
    CanDataImportant.can_id = can_receive_data.rx_efid;
    if (InsertQueue (&CanQueueImportant, CanDataImportant) == ERROR) // 队列插入数据
    {
    }
}

uint8_t CAN_Send_Msg (uint8_t *msg, uint8_t len, uint32_t Ext_Id)
{

    transmit_message.tx_efid = Ext_Id;
    transmit_message.tx_ft   = CAN_FT_DATA;     // 数据帧
    transmit_message.tx_ff   = CAN_FF_EXTENDED; // 拓展帧
    transmit_message.tx_dlen = len;

    for (uint8_t i = 0; i < len; i++)
        transmit_message.tx_data[i] = msg[i];

    can_message_transmit (CAN1, &transmit_message);
    return 1;
}

/****************************************************
 *  函 数 名：InsertQueue
 *  函数功能：队列插入数据
 *  入口参数：Q 待插入队列    e 待插入数据
 *  说    明：
 ****************************************************/
uint8_t InsertQueue (SqQueue *Q, CanData_TypeDef e)
{                                              /* 插入元素e为Q的新的队尾元素 */
    if ((Q->rear + 1) % MAX_QSIZE == Q->front) /* 队列满 */
        return ERROR;
    Q->CanBuf[Q->rear] = e;
    Q->rear            = (Q->rear + 1) % MAX_QSIZE;
    return SUCCESS;
}

/****************************************************
 *  函 数 名：GetHead
 *  函数功能：获取对头数据
 *  入口参数：Q 队列
 *  说    明：
 ****************************************************/
uint8_t GetHead (SqQueue *Q, CanData_TypeDef *e)
{ /* 若队列不空，则用e返回Q的队头元素，并返回OK；否则返回ERROR */

    if (can_message_page > 80)
        return ERROR;

    if (Q->front == Q->rear) /* 队列空 */
        return ERROR;
    *e       = Q->CanBuf[Q->front];
    Q->front = (Q->front + 1) % MAX_QSIZE;
    return SUCCESS;
}
