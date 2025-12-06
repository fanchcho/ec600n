#include "gpioconfig.h"
#include "FreeRTOS.h"
#include "string.h"
#include "task.h"
#include "usart.h"

void gpio_led_config (void)
{
    rcu_periph_clock_enable (RCU_GPIOC);

    gpio_mode_set (GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLDOWN, GPIO_PIN_3);
    gpio_mode_set (GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLDOWN, GPIO_PIN_2);

    gpio_bit_write (GPIOC, GPIO_PIN_2, SET);
    gpio_bit_write (GPIOC, GPIO_PIN_3, SET);
}

/*
        函数作用：MCU控制EC600N开机引脚
*/

void gpio_ON_OFF_MCU_config (void)
{
    rcu_periph_clock_enable (RCU_GPIOB);
    rcu_periph_clock_enable (RCU_GPIOC);

    gpio_mode_set (GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_4);
    gpio_mode_set (GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_3);
    gpio_mode_set (GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP, GPIO_PIN_8);

    gpio_bit_write (GPIOB, GPIO_PIN_3, SET);
    vTaskDelay (1000);
    gpio_bit_write (GPIOB, GPIO_PIN_3, RESET);

    gpio_bit_write (GPIOB, GPIO_PIN_4, SET);
    vTaskDelay (2000);
    gpio_bit_write (GPIOB, GPIO_PIN_4, RESET);
}
