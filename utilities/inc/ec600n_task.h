
#ifndef EC600N_TASK_H
#define EC600N_TASK_H

#ifdef cplusplus
extern "C" {
#endif

#include "can.h"
#include "candata.h"
#include "gd32f4xx.h"

#define MAXDATASIZE 1024 * 2 // 缓存区数据最大长度

typedef struct
{
    uint8_t ec600n_TASK_status;          // 模组任务状态
    uint8_t ec600n_TCP_status;           // TCP任务状态
    uint8_t ec600n_MQTT_status;          // MQTT任务状态
    uint8_t ec600n_SIM_status;           // SIM卡状态
    uint8_t ec600n_CS_status;            // CS业务状态
    uint8_t ec600n_PS_status;            // PS业务状态
    uint8_t ec600n_CSQ_status;           // 信号量标志位
    uint8_t ec600n_CSQ_data;             // 信号量数据
    uint8_t ec600n_IMEI_data[15];        // 模组IMEI码数据
    uint8_t ec600n_data_rx[MAXDATASIZE]; // 模组数据接收缓冲区
    uint8_t ec600n_senddata_counter;
    uint8_t ec600n_senddata_sign;
} ec600n_module_TypeDef;

extern ec600n_module_TypeDef g_ec600n_module;

#define RECIVE_YES_DATA        1
#define RECIVE_NOT_DATA        2

#define EC600N_init_SUCCESS    1

#define EC600N_TCP_init_OPEN   1
#define EC600N_TCP_init_CLOSE  0

#define EC600N_MQTT_init_OPEN  1
#define EC600N_MQTT_init_CLOSE 0

#define EC600N_WAITING_PROCESS 0x63
#define DELAY_TIME             500
#define CLINET_DATA_SEND_DELAY 10 // 上传数据延迟 单位1/100ms

extern uint8_t can_message_page;

void    ec600n_task_state_init (void);
void    ec600n_transmit_data (uint8_t ec600n_status);
void    candata_packing (uint8_t ec600n_status, CanData_TypeDef *rx_msg);
void    rs485data_packing (uint8_t ec600n_status, uint8_t *ec600n_task_data);
void    ethdata_packing (uint8_t ec600n_status, uint8_t *ec600n_task_data, uint8_t len);
uint8_t my_itoa (uint8_t x);

#endif
