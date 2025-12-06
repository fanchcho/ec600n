/*!
    \file  gd32f4xx_enet_eval.h
    \brief the header file of gd32f4xx_enet_eval

    \version 2016-08-15, V1.0.0, demo for GD32F4xx
    \version 2018-12-12, V2.0.0, demo for GD32F4xx
*/

/*
    Copyright (c) 2018, GigaDevice Semiconductor Inc.

    Redistribution and use in source and binary forms, with or without modification,
are permitted provided that the following conditions are met:

    1. Redistributions of source code must retain the above copyright notice, this
       list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice,
       this list of conditions and the following disclaimer in the documentation
       and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors
       may be used to endorse or promote products derived from this software without
       specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT,
INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY
OF SUCH DAMAGE.
*/

#ifndef GD32F4xx_ENET_EVAL_H
#define GD32F4xx_ENET_EVAL_H

#define ENET_REF_CLK      GPIO_PIN_1
#define ENET_REF_CLK_Port GPIOA
#define ENET_MDC          GPIO_PIN_1
#define ENET_MDC_Port     GPIOC
#define ENET_MDIO         GPIO_PIN_2
#define ENET_MDIO_Port    GPIOA
#define ENET_CRSDV        GPIO_PIN_7
#define ENET_CRSDV_Port   GPIOA
#define ENET_RXD0         GPIO_PIN_4
#define ENET_RXD0_Port    GPIOC
#define ENET_RXD1         GPIO_PIN_5
#define ENET_RXD1_Port    GPIOC
#define ENET_TXEN         GPIO_PIN_11
#define ENET_TXEN_Port    GPIOB
#define ENET_RXER         GPIO_PIN_14
#define ENET_RXER_Port    GPIOB
#define ENET_TXD0         GPIO_PIN_12
#define ENET_TXD0_Port    GPIOB
#define ENET_TXD1         GPIO_PIN_13
#define ENET_TXD1_Port    GPIOB

#define ENET_RESET        GPIO_PIN_5
#define ENET_RESET_Port   GPIOA

/* function declarations */
/* setup ethernet system(GPIOs, clocks, MAC, DMA, systick) */
void enet_system_setup (void);

#endif /* GD32F4xx_ENET_EVAL_H */
