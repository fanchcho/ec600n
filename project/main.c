/*!
    \file  main.c
    \brief systick LED demo
*/

/*
    Copyright (C) 2016 GigaDevice

    2016-12-19, V1.0.0, demo for GD32F4xx
*/

#include "main.h"
#include "FreeRTOS.h"
#include "can.h"
#include "ec600n_mqtt.h"
#include "ec600n_task.h"
#include "ec600n_tcp.h"
#include "gd32f4xx.h"
#include "gd32f4xx_enet_eval.h"
#include "gpioconfig.h"
#include "hello_gigadevice.h"
#include "netconf.h"
#include "rs485.h"
#include "systick.h"
#include "task.h"
#include "tcp_client.h"
#include "tcpip.h"
#include "udp_echo.h"
#include "usart.h"

// 任务参数--------------------------
#define START_TASK_PRIO 1                     // 优先级
#define START_STK_SIZE  128                   // 堆栈大小
TaskHandle_t StartTask_Handler;               // 任务句柄
void         start_task (void *pvParameters); // 任务函数

#define TASK1_TASK_PRIO 1
#define TASK1_STK_SIZE  128
TaskHandle_t Task1Task_Handler;
void         task1_task (void *pvParameters);

#define TASK2_TASK_PRIO 1
#define TASK2_STK_SIZE  128
TaskHandle_t Task2Task_Handler;
void         task2_task (void *pvParameters);

#define TASK3_TASK_PRIO 1
#define TASK3_STK_SIZE  128
TaskHandle_t Task3Task_Handler;
void         task3_task (void *pvParameters);

#define TASK4_TASK_PRIO 1
#define TASK4_STK_SIZE  128
TaskHandle_t Task4Task_Handler;
void         task4_task (void *pvParameters);

#define TASK5_TASK_PRIO 1
#define TASK5_STK_SIZE  128
TaskHandle_t Task5Task_Handler;
void         task5_task (void *pvParameters);

extern ec600n_module_TypeDef g_ec600n_module;
extern SqQueue               CanQueueImportant; // CAN重要数据队列

/*!
    \brief      main function
    \param[in]  none
    \param[out] none
    \retval     none
*/
int main (void)
{

    systick_config();
    nvic_priority_group_set (NVIC_PRIGROUP_PRE4_SUB0);

    /***********创建开始任务*************/
    xTaskCreate ((TaskFunction_t) start_task,          // 任务函数
                 (const char *) "start_task",          // 任务名称
                 (uint16_t) START_STK_SIZE,            // 任务堆栈大小
                 (void *) NULL,                        // 传递给任务函数的参数
                 (UBaseType_t) START_TASK_PRIO,        // 任务优先级
                 (TaskHandle_t *) &StartTask_Handler); // 任务句柄
    // 开启任务调度
    vTaskStartScheduler();

    while (1)
    {
    }
}

// 开始任务函数
void start_task (void *pvParameters)
{
    taskENTER_CRITICAL(); // 进入临界区

    /*创建4G模组任务*/
    xTaskCreate ((TaskFunction_t) task1_task,
                 (const char *) "task1_task",
                 (uint16_t) TASK1_STK_SIZE,
                 (void *) NULL,
                 (UBaseType_t) TASK1_TASK_PRIO,
                 (TaskHandle_t *) &Task1Task_Handler);

    /*创建CAN任务*/
    xTaskCreate ((TaskFunction_t) task2_task,
                 (const char *) "task2_task",
                 (uint16_t) TASK2_STK_SIZE,
                 (void *) NULL,
                 (UBaseType_t) TASK2_TASK_PRIO,
                 (TaskHandle_t *) &Task2Task_Handler);

    /*创建以太网任务*/
    xTaskCreate ((TaskFunction_t) task3_task,
                 (const char *) "task3_task",
                 (uint16_t) TASK3_STK_SIZE,
                 (void *) NULL,
                 (UBaseType_t) TASK3_TASK_PRIO,
                 (TaskHandle_t *) &Task3Task_Handler);

    /*创建485任务*/
    xTaskCreate ((TaskFunction_t) task4_task,
                 (const char *) "task4_task",
                 (uint16_t) TASK4_STK_SIZE,
                 (void *) NULL,
                 (UBaseType_t) TASK4_TASK_PRIO,
                 (TaskHandle_t *) &Task4Task_Handler);

    /*创建ec600n发送任务*/
    xTaskCreate ((TaskFunction_t) task5_task,
                 (const char *) "task5_task",
                 (uint16_t) TASK5_STK_SIZE,
                 (void *) NULL,
                 (UBaseType_t) TASK5_TASK_PRIO,
                 (TaskHandle_t *) &Task5Task_Handler);

    vTaskDelete (StartTask_Handler); // 删除开始任务
    taskEXIT_CRITICAL();             // 退出临界区
}

/*4G模组函数*/
void task1_task (void *pvParameters)
{
    /*初始化模组uart*/
    gd_eval_com_init (EVAL_COM0);
    /*初始化完成LED绿灯*/
    gpio_led_config();
    /*模组连接服务器，协议内容初始化*/
    ec600n_task_state_init();
    while (1)
    {
        /*进入模组开机模式状态*/
        //		ec600n_tcp_control();
        //		ec600n_handle_tcp_data();

        ec600n_mqtt_control();
        ec600n_handle_mqtt_data();

        ec600n_mqtt_count_task (g_ec600n_module.ec600n_TASK_status);
        vTaskDelay (100);
    }
}

/*CAN任务函数*/
void task2_task (void *pvParameters)
{
    CanData_TypeDef element;
    can_net_config();
    elc_can_init();

    while (1)
    {
        if (GetHead (&CanQueueImportant, &element) != ERROR)
        {
            candata_packing (g_ec600n_module.ec600n_TASK_status, &element);
        }
    }
}

/*485任务函数*/
void task4_task (void *pvParameters)
{

    elc_485_init();
    while (1)
    {
        re485_send_data (rs485_tx_buf, 6);
        vTaskDelay (1000);
    }
}

void task5_task (void *pvParameters)
{

    while (1)
    {
        ec600n_transmit_data (g_ec600n_module.ec600n_TASK_status);
    }
}

/*以太网任务函数*/
void task3_task (void *pvParameters)
{
    /* configure ethernet (GPIOs, clocks, MAC, DMA) */
    enet_system_setup();
    /* initilaize the LwIP stack */
    lwip_stack_init();

    /* initilaize the tcp client: echo 1026 */
    tcp_client_init();
    //	/* initilaize the tcp server: telnet 8000 */
    //	hello_gigadevice_init();

    //  /* initilaize the udp: echo 1025 */
    //    udp_echo_init();

    while (1)
    {
        check_ethwire_status();
        vTaskDelay (2000);
    }
}
