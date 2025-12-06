#include "ec600n_tcp.h"
#include "FreeRTOS.h"
#include "ec600n_task.h"
#include "gpioconfig.h"
#include "string.h"
#include "task.h"
#include "usart.h"
#include <stdbool.h>

extern ec600n_module_TypeDef g_ec600n_module;

/*!
        函数作用：串口发送EC600N命令过程
*/
void ec600n_tcp_control (void)
{
    if (g_ec600n_module.ec600n_TASK_status == EC600N_init_SUCCESS)
    {
        return;
    }
    if (g_ec600n_module.ec600n_TCP_status == EC600N_WAITING_PROCESS)
    {
        return;
    }
    else
    {
        if (g_ec600n_module.ec600n_TCP_status == EC600N_TCP_CONNECT)
            return;
    }

    switch (g_ec600n_module.ec600n_TCP_status)
    {
        case EC600N_ON_OFF_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_AT_AT_COMMAND;
            gpio_ON_OFF_MCU_config();
            vTaskDelay (DELAY_TIME * 20);
        case EC600N_AT_AT_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            rx_counter                        = 0;
            usart_sendbuffer ((unsigned char *) AT_AT, sizeof (AT_AT));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_CPIN_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CPIN, sizeof (AT_CPIN));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_CSQ_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CSQ, sizeof (AT_CSQ));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_CREG_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CREG, sizeof (AT_CREG));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_CGREG_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CGREG, sizeof (AT_CGREG));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_CEREG_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CEREG, sizeof (AT_CEREG));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_QICSGP_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QICSGP, sizeof (AT_QICSGP));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_QIDEACT_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QIDEACT, sizeof (AT_QIDEACT));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QISTATE_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QISTATE, sizeof (AT_QISTATE));
            vTaskDelay (DELAY_TIME);
            break;
        case EC600N_AT_QIOPEN_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_TCP_CONNECT;
            usart_sendbuffer ((unsigned char *) AT_QIOPEN, sizeof (AT_QIOPEN));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_GSN_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_GSN, sizeof (AT_GSN));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_CGATT_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CGATT, sizeof (AT_CGATT));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QCFG_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QCFG, sizeof (AT_QCFG));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QNWINFO_COMMAND:
            g_ec600n_module.ec600n_TCP_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QNWINFO, sizeof (AT_QNWINFO));
            vTaskDelay (DELAY_TIME);
            break;

        default:
            break;
    }
}

void ec600n_handle_tcp_data (void)
{
    uint8_t handle_recive_data[128] = {0};

    if (g_ec600n_module.ec600n_TASK_status == EC600N_init_SUCCESS)
        return;

    if (g_ec600n_module.ec600n_TCP_status == EC600N_TCP_CONNECT)
    {
        vTaskDelay (1000);
        memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
        // 判断回复内容是否CONNECT
        if ((handle_recive_data[49] == 'C') && (handle_recive_data[55]) == 'T')
        {
            g_ec600n_module.ec600n_TCP_status  = EC600N_TCP_CONNECT_SUCCESS;
            g_ec600n_module.ec600n_TASK_status = EC600N_init_SUCCESS;
        }
        else
        {

            g_ec600n_module.ec600n_TCP_status = EC600N_TCP_CONNECT_FAIL;
        }
        memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
    }

    if (g_ec600n_module.ec600n_TCP_status == EC600N_WAITING_PROCESS)
    {
        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_AT, (sizeof (AT_AT) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (g_ec600n_module.ec600n_data_rx));
            // 判断回复内容是否OK
            if ((handle_recive_data[5] == 'O') && (handle_recive_data[6] == 'K'))
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_CPIN_COMMAND;
            }
            else
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CPIN, (sizeof (AT_CPIN) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (g_ec600n_module.ec600n_data_rx));
            // 判断回复内容是否OK
            if ((handle_recive_data[27] == 'O') && (handle_recive_data[28]) == 'K')
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_CSQ_COMMAND;
            }
            else
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CSQ, (sizeof (AT_CSQ) - 1))) // 信号量（0-10-31）
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (g_ec600n_module.ec600n_data_rx));
            // 判断回复内容是否OK
            if ((handle_recive_data[24] == 'O') && (handle_recive_data[25]) == 'K')
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_CREG_COMMAND;
            }
            else
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CREG, (sizeof (AT_CREG) - 1))) // CS业务
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (g_ec600n_module.ec600n_data_rx));
            // 判断回复内容是否OK
            if ((handle_recive_data[25] == 'O') && (handle_recive_data[26]) == 'K')
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_CGREG_COMMAND;
            }
            else
            {

                g_ec600n_module.ec600n_TCP_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CGREG, (sizeof (AT_CGREG) - 1))) // PS业务
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (g_ec600n_module.ec600n_data_rx));
            // 判断回复内容是否OK
            if ((handle_recive_data[27] == 'O') && (handle_recive_data[28]) == 'K')
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_GSN_COMMAND;
            }
            else
            {
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_GSN, (sizeof (AT_GSN) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (g_ec600n_module.ec600n_data_rx));
            if ((handle_recive_data[28] == 'O') && (handle_recive_data[29]) == 'K')
            {
                memcpy (g_ec600n_module.ec600n_IMEI_data, &(g_ec600n_module.ec600n_data_rx[9]), sizeof (g_ec600n_module.ec600n_IMEI_data));
                g_ec600n_module.ec600n_TCP_status = EC600N_AT_QIOPEN_COMMAND;
            }
        }
        memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
    }
}
