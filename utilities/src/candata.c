#include "candata.h"
#include "can.h"
#include "ec600n_tcp.h"
#include "global.h"
#include <string.h>

uint8_t can_tx_buffer[8] = {1, 1, 2, 2, 3, 3, 4, 4};
uint8_t can_rx_buffer[8];

void Canbus_Data (CanData_TypeDef *rx_msg)
{
    switch (rx_msg->can_id)
    {
        case CAN_VIN_CODE_RXID:
            rec_bams_can_vin_code (rx_msg);
            break;

        case 2:

            break;
    }
}

void rec_bams_can_vin_code (CanData_TypeDef *rx_msg)
{

    uint8_t can_tx_buf[8];

    can_tx_buf[0] = 0;
    can_tx_buf[1] = 1;
    can_tx_buf[2] = 2;
    can_tx_buf[3] = 3;
    can_tx_buf[4] = 4;
    can_tx_buf[5] = 5;
    can_tx_buf[6] = 6;
    can_tx_buf[7] = 7;

    CAN_Send_Msg (can_tx_buf, 8, CAN_VIN_CODE_RXID);
}
