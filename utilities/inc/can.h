#ifndef _CAN_H
#define _CAN_H

#include "gd32f4xx.h"
#include "gd32f4xx_can.h"
#include "global.h"

#define CAN_BAUDRATE   250    // 默认250k
#define MAX_QSIZE      (512u) /* 最大队列长度 */

#define ELC_CAN        CAN1
#define ELC_CAN_CLOCK  RCU_CAN1
#define ELC_PORT_CLOCK RCU_GPIOB
#define ELC_CAN_AF     GPIO_AF_9

#define CAN_PORT       GPIOB
#define CAN_RX_PIN     GPIO_PIN_5
#define CAN_TX_PIN     GPIO_PIN_6

typedef struct
{
    CanData_TypeDef CanBuf[MAX_QSIZE];
    uint16_t        front;
    uint16_t        rear;
} SqQueue;

void can_net_config (void);
void elc_can_init (void);

uint8_t CAN_Send_Msg (uint8_t *msg, uint8_t len, uint32_t Ext_Id);

void InitQueue (SqQueue *Q); // 初始化队列

uint8_t GetHead (SqQueue *Q, CanData_TypeDef *e); // 获取对头数据

uint8_t InsertQueue (SqQueue *Q, CanData_TypeDef e); // 队列插入数据

uint8_t IsQueueEmpty (const SqQueue *Q); // 查询队列是否为空

#endif
