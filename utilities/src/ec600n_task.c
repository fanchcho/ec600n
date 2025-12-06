#include "ec600n_task.h"
#include "FreeRTOS.h"
#include "can.h"
#include "candata.h"
#include "ec600n_mqtt.h"
#include "ec600n_tcp.h"
#include "gpioconfig.h"
#include "rs485.h"
#include "string.h"
#include "task.h"
#include "usart.h"
#include <stdlib.h>

ec600n_module_TypeDef g_ec600n_module;

static uint8_t  uart_send_data[MAXDATASIZE]  = {0};
static uint8_t  send_data[MAXDATASIZE]       = {0};
static uint8_t  publish_message_datahead[40] = {0};
static uint16_t datalen                      = 0;
uint8_t         can_message_page             = 0;

void ec600n_task_state_init (void)
{

    g_ec600n_module.ec600n_TCP_status  = EC600N_TCP_init_CLOSE;
    g_ec600n_module.ec600n_MQTT_status = EC600N_MQTT_init_OPEN;
}

/*
    MQTT协议头部内容
*/
uint8_t mqtt_publiash_message (uint16_t len)
{

    uint8_t message_datahead_cnt = 0;

    publish_message_datahead[message_datahead_cnt++] = '3';
    publish_message_datahead[message_datahead_cnt++] = '2';
    if (len <= 0x7F)
    {
        publish_message_datahead[message_datahead_cnt++] =
            my_itoa ((len >> 4) & 0xF);
        publish_message_datahead[message_datahead_cnt++] =
            my_itoa ((len >> 0) & 0xF);
    }
    else if (len > 127 && len <= 0x3FFF)
    {
        publish_message_datahead[message_datahead_cnt++] =
            my_itoa ((len >> 12) & 0xF);
        publish_message_datahead[message_datahead_cnt++] =
            my_itoa ((len >> 8) & 0xF);
        publish_message_datahead[message_datahead_cnt++] =
            my_itoa ((len >> 4) & 0xF);
        publish_message_datahead[message_datahead_cnt++] =
            my_itoa ((len >> 0) & 0xF);
    }
    publish_message_datahead[message_datahead_cnt++] = '0';
    publish_message_datahead[message_datahead_cnt++] = '0';
    publish_message_datahead[message_datahead_cnt++] = '0';
    publish_message_datahead[message_datahead_cnt++] = 'F';
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[0];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[1];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[2];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[3];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[4];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[5];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[6];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[7];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[8];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[9];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[10];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[11];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[12];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[13];
    publish_message_datahead[message_datahead_cnt++] =
        g_ec600n_module.ec600n_IMEI_data[14];
    publish_message_datahead[message_datahead_cnt++] = '0';
    publish_message_datahead[message_datahead_cnt++] = '0';
    publish_message_datahead[message_datahead_cnt++] = '0';
    publish_message_datahead[message_datahead_cnt++] = '1';

    return message_datahead_cnt;
}

void ec600n_transmit_data (uint8_t ec600n_status)
{

    if (ec600n_status != 1)
        return;

    if (g_ec600n_module.ec600n_senddata_sign == RECIVE_NOT_DATA)
        return;

    if (g_ec600n_module.ec600n_senddata_counter < CLINET_DATA_SEND_DELAY)
        return;

    uint16_t AT_PUBEX_LEN      = 0;
    uint8_t  message_headlen   = 0;
    char     at_mqtt_data[100] = {0};
    uint16_t datasendlen       = 0;

    g_ec600n_module.ec600n_senddata_counter = 0;
    datasendlen                             = datalen;
    datalen                                 = 0;

    message_headlen = mqtt_publiash_message (datasendlen + 23);
    AT_PUBEX_LEN =
        ec600n_mqtt_data (at_mqtt_data, (datasendlen + message_headlen));

    if (AT_PUBEX_LEN > 0)
    {
        memset (g_ec600n_module.ec600n_data_rx, 0,
                sizeof (g_ec600n_module.ec600n_data_rx));
        usart_sendbuffer ((uint8_t *) at_mqtt_data, AT_PUBEX_LEN);

        memcpy (send_data, publish_message_datahead, message_headlen);

        for (int i = 0; i < datasendlen; i++)
        {
            send_data[message_headlen + i] = uart_send_data[i];
        }
    }

    while (1)
    {
        if (g_ec600n_module.ec600n_data_rx[AT_PUBEX_LEN] == '>')
        {
            memset (g_ec600n_module.ec600n_data_rx, 0,
                    sizeof (g_ec600n_module.ec600n_data_rx));
            usart_sendbuffer ((uint8_t *) send_data,
                              (datasendlen + message_headlen));
            g_ec600n_module.ec600n_senddata_sign = RECIVE_NOT_DATA;
            can_message_page                     = 0;
            return;
        }
    }
}

/*!
        函数作用：can数据打包
*/

void candata_packing (uint8_t ec600n_status, CanData_TypeDef *rx_msg)
{

    if (ec600n_status != 1)
        return;

    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 28) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 24) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 20) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 16) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 12) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 8) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->can_id >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[0] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[0] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[1] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[1] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[2] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[2] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[3] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[3] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[4] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[4] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[5] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[5] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[6] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[6] >> 0) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[7] >> 4) & 0xF);
    if (datalen < MAXDATASIZE)
        uart_send_data[datalen++] = my_itoa ((rx_msg->buf[7] >> 0) & 0xF);

    g_ec600n_module.ec600n_senddata_sign = RECIVE_YES_DATA;
    can_message_page++;
}

/*!
        函数作用：485数据透传
*/

void ec600n_transmit_rs485data (uint8_t  ec600n_status,
                                uint8_t *ec600n_task_data)
{
    if (ec600n_status != 1)
        return;
}

/*!
        函数作用：以太网数据透传
*/

void ec600n_transmit_ethdata (uint8_t ec600n_status, uint8_t *ec600n_task_data,
                              uint8_t len)
{
    if (ec600n_status != 1)
        return;
}

uint8_t my_itoa (uint8_t x)
{
    if (x < 0x0A)
    {
        return (x + 0x30);
    }
    else
    {
        return (x + 0x37);
    }
}
