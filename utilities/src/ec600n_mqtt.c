#include "ec600n_mqtt.h"
#include "FreeRTOS.h"
#include "ec600n_task.h"
#include "ec600n_tcp.h"
#include "gpioconfig.h"
#include "string.h"
#include "task.h"
#include "usart.h"
#include <stdbool.h>
#include <stdio.h>

extern ec600n_module_TypeDef g_ec600n_module;

void ec600n_mqtt_control (void)
{
    if (g_ec600n_module.ec600n_TASK_status == EC600N_init_SUCCESS)
    {
        return;
    }
    if (g_ec600n_module.ec600n_MQTT_status == EC600N_WAITING_PROCESS)
    {
        return;
    }

    switch (g_ec600n_module.ec600n_MQTT_status)
    {

        case EC600N_ON_OFF_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_AT_AT_COMMAND;
            gpio_ON_OFF_MCU_config();
            vTaskDelay (DELAY_TIME * 20);
        case EC600N_AT_AT_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_AT, sizeof (AT_AT));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_CPIN_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CPIN, sizeof (AT_CPIN));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_CSQ_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CSQ, sizeof (AT_CSQ));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_CREG_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CREG, sizeof (AT_CREG));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_CGREG_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_CGREG, sizeof (AT_CGREG));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_GSN_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_GSN, sizeof (AT_GSN));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QMTCFG_0_COMMAND:
            usart_sendbuffer ((unsigned char *) AT_QMTCFG_0, sizeof (AT_QMTCFG_0));
            vTaskDelay (DELAY_TIME);
        case EC600N_AT_QMTCFG_1_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QMTCFG_1, sizeof (AT_QMTCFG_1));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QMTOPEN_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QMTOPEN, sizeof (AT_QMTOPEN));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QMTCONN_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QMTCONN, sizeof (AT_QMTCONN));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QMTSUB_0_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QMTSUB_0, sizeof (AT_QMTSUB_0));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QMTSUB_1_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QMTSUB_1, sizeof (AT_QMTSUB_1));
            vTaskDelay (DELAY_TIME);
            break;

        case EC600N_AT_QMTUNS_1_COMMAND:
            g_ec600n_module.ec600n_MQTT_status = EC600N_WAITING_PROCESS;
            usart_sendbuffer ((unsigned char *) AT_QMTUNS_1, sizeof (AT_QMTUNS_1));
            vTaskDelay (DELAY_TIME);
            break;
    }
}

void ec600n_handle_mqtt_data (void)
{
    uint8_t handle_recive_data[150] = {0};

    if (g_ec600n_module.ec600n_TASK_status == EC600N_init_SUCCESS)
    {
        return;
    }

    if (g_ec600n_module.ec600n_MQTT_status == EC600N_WAITING_PROCESS)
    {
        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, (unsigned char *) AT_AT, (sizeof (AT_AT) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            // 判断回复内容是否OK
            if ((handle_recive_data[5] == 'O') && (handle_recive_data[6] == 'K'))
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_CPIN_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
            else
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CPIN, (sizeof (AT_CPIN) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            // 判断回复内容是否OK
            if ((handle_recive_data[27] == 'O') && (handle_recive_data[28]) == 'K')
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_CSQ_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
            else
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CSQ, (sizeof (AT_CSQ) - 1))) // 信号量（0-10-31）
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            // 判断回复内容是否OK
            if ((handle_recive_data[24] == 'O') && (handle_recive_data[25]) == 'K')
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_CREG_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
            else
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CREG, (sizeof (AT_CREG) - 1))) // CS业务
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            // 判断回复内容是否OK
            if ((handle_recive_data[25] == 'O') && (handle_recive_data[26]) == 'K')
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_CGREG_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
            else
            {

                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_CGREG, (sizeof (AT_CGREG) - 1))) // PS业务
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            // 判断回复内容是否OK
            if ((handle_recive_data[27] == 'O') && (handle_recive_data[28]) == 'K')
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_GSN_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
            else
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_AT_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_GSN, (sizeof (AT_GSN) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            if ((handle_recive_data[28] == 'O') && (handle_recive_data[29]) == 'K')
            {
                memcpy (g_ec600n_module.ec600n_IMEI_data, &(g_ec600n_module.ec600n_data_rx[9]), sizeof (g_ec600n_module.ec600n_IMEI_data));
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_QMTCFG_0_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_QMTCFG_1, (sizeof (AT_QMTCFG_1) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            if ((handle_recive_data[88] == 'O') && (handle_recive_data[89]) == 'K')
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_QMTOPEN_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_QMTOPEN, (sizeof (AT_QMTOPEN) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            if ((handle_recive_data[59] == 'O') && (handle_recive_data[60]) == 'K')
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_QMTCONN_COMMAND;
                memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
            }
            else
            {
                g_ec600n_module.ec600n_MQTT_status = EC600N_AT_QMTCFG_0_COMMAND;
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_QMTCONN, (sizeof (AT_QMTCONN) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            if ((handle_recive_data[42] == 'O') && (handle_recive_data[43]) == 'K')
            {
                if (handle_recive_data[61] == '0')
                {
                    g_ec600n_module.ec600n_MQTT_status = EC600N_AT_QMTSUB_0_COMMAND;
                    memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
                }
            }
        }

        if (0 == memcmp (g_ec600n_module.ec600n_data_rx, AT_QMTSUB_0, (sizeof (AT_QMTSUB_0) - 1)))
        {
            memcpy (handle_recive_data, g_ec600n_module.ec600n_data_rx, sizeof (handle_recive_data));
            if ((handle_recive_data[77] == 'O') && (handle_recive_data[78]) == 'K')
            {
                if (handle_recive_data[97] == '0')
                {
                    g_ec600n_module.ec600n_TASK_status = EC600N_init_SUCCESS;
                    g_ec600n_module.ec600n_MQTT_status = EC600N_MQTT_CONNECT_SUCCESS;
                    memset (g_ec600n_module.ec600n_data_rx, 0, sizeof (g_ec600n_module.ec600n_data_rx));
                    gpio_bit_write (GPIOC, GPIO_PIN_2, RESET);
                }
            }
        }

        //				if(0 == memcmp(g_ec600n_module.ec600n_data_rx,AT_QMTSUB_1,(sizeof(AT_QMTSUB_1)-1)))
        //				{
        //						memcpy(handle_recive_data,g_ec600n_module.ec600n_data_rx,sizeof(handle_recive_data));
        //						if((handle_recive_data[76]=='O')&&(handle_recive_data[77]) =='K')
        //						{
        //							if(handle_recive_data[96]=='0')
        //							{
        //								g_ec600n_module.ec600n_TASK_status 	= EC600N_init_SUCCESS;
        //								g_ec600n_module.ec600n_MQTT_status	= EC600N_MQTT_CONNECT_SUCCESS;
        //								memset(g_ec600n_module.ec600n_data_rx,0,sizeof(g_ec600n_module.ec600n_data_rx));
        //							}
        //						}
        //				}
    }
}

void ec600n_mqtt_count_task (uint8_t ec600n_status)
{
    if (ec600n_status != 1)
        return;

    if ((g_ec600n_module.ec600n_senddata_sign == RECIVE_YES_DATA) && (g_ec600n_module.ec600n_senddata_counter < 100))
    {
        g_ec600n_module.ec600n_senddata_counter++;
    }
}

uint16_t ec600n_mqtt_data (char *data, uint16_t len)
{
    sprintf (data, "AT+QMTPUBEX=0,0,0,0,\"/h1guV0Tksun/ESS_device_2/user/rawdata_post\",%d\r\r\n", len);
    return strlen (data);
}
