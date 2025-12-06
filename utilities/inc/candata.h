#ifndef _CANDATA_H
#define _CANDATA_H

#include "can.h"
#include "gd32f4xx.h"
#include "gd32f4xx_can.h"

#define CAN_VIN_CODE_RXID 0x18FF0000

extern uint8_t can_tx_buffer[8];
extern uint8_t can_rx_buffer[8];

void Canbus_Data (CanData_TypeDef *rx_msg);

void rec_bams_can_vin_code (CanData_TypeDef *rx_msg);

#endif
