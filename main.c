// https://github.com/cpq/bare-metal-programming-guide

// Programming for the stm32 bluepill which uses the stm32f103c8t6 - medium density (64KiB flash, 20KiB sram)
// Datasheet: https://www.st.com/resource/en/datasheet/stm32f103c8.pdf
// Useful programming reference manual sections:
// Memory map: https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=51

#include <stdint.h>
#include <stdbool.h>

#include "main.h"

#include "bit.h"
#include "gpio.h"
#include "afio.h"
#include "rcc.h"
#include "systick.h"
#include "software_timer.h"
#include "usart.h"
#include "stdio.h"

#define HSE_MHZ 8
#define SYSCLK_MHZ 72
#define MILLION 1000000
#define SYSCLK ((uint64_t)SYSCLK_MHZ * MILLION)

#define TICKS_PER_SEC 2000

static inline void spin(volatile uint32_t count) {
  while (count--) (void) 0;
}
int main(void) {

    // Clock setup
    {
        clock_config_t clock_config = {
            .use_hse = true,
            .use_pll = true,
            .div_hse = false,
            .pll_mul = PLL_9X,
            .h_pre = SYSCLK_DIV1,       // 72 MHz
            .pre_1 = HCLK_DIV2,         // 36 MHz (APB1)
            .pre_2 = HCLK_DIV1,         // 72 MHz (APB2)
            .adc_pre = PCLK2_DIV2,      // 36 MHz
        };

        configure_clocks(&clock_config, SYSCLK_MHZ);

        // Clocked by APB2
        enable_gpio_clock('A');
        enable_gpio_clock('C');
        enable_afio_clock();

        // MCO for debugging clock configuration
        // pin_t mco = PIN('A', 8);
        // setup_gpio_w_speed(mco, ALTERNATE_PUSH_PULL_OUTPUT, GPIO_MAX_50MHZ);
    }


    pin_t led = PIN('C', 13); // Note LED is active low
    setup_gpio(led, PUSH_PULL_OUTPUT);
    systick_init(SYSCLK / TICKS_PER_SEC); // Setup systick

    // Setup USART1 for printf
    {
        pin_t tx = PIN('A', 9); 
        pin_t rx = PIN('A', 10); 
        setup_gpio(tx, ALTERNATE_PUSH_PULL_OUTPUT);
        setup_gpio(rx, FLOATING_INPUT);
        usart_t* usart_1 = usart_init(1, NO_REMAP, SYSCLK, 115200);
        (void) usart_1;
    }

    // 2 Hz software timer
    software_timer_t stimer = construct_stimer(TICKS_PER_SEC, 2, get_ticks(), PERIODIC_ST, calc_ticks_ff);

    // This would be a 2 second period software timer
    // software_timer_t stimer = construct_stimer(TICKS_PER_SEC, 2000, get_ticks(), PERIODIC_ST, calc_ticks_ft);

    bool led_state = false;
    while (true) {

        // Led will flash at 1/2 software timer frequency (1 Hz)
        if (is_stimer_finished(&stimer, get_ticks())) {
            printf("Hello world. Current ticks: %lu\r\n", get_ticks());
            led_state = !led_state;
            write_gpio(led, led_state); 
        }
    }

    return 0;
}