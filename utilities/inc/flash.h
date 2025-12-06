#ifndef FLASH_H
#define FLASH_H

#include "gd32f4xx.h"

/* Exported types ------------------------------------------------------------*/
/**
 * @brief FLASH Status
 */
typedef enum
{
    FLASH_BUSY = 1,
    FLASH_ERROR_RD,
    FLASH_ERROR_PGS,
    FLASH_ERROR_PGP,
    FLASH_ERROR_PGA,
    FLASH_ERROR_WRP,
    FLASH_ERROR_PROGRAM,
    FLASH_ERROR_OPERATION,
    FLASH_COMPLETE
} FLASH_Status;

#endif
