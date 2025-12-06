// https://github.com/cpq/bare-metal-programming-guide

// Programming for the stm32 bluepill which uses the stm32f103c8t6 - medium density (64KiB flash, 20KiB sram)
// Useful reference manual sections:
// Memory map: https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=51
// Vector table: https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=204
// RCC registers: https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=99

#include <stdint.h>
#include <stdbool.h>

#include "gpio.h"
#include "rcc.h"
#include "systick.h"
#include "software_timer.h"

#define CLOCK_SPEED 8000000
#define TICKS_PER_SEC 1000


int main(void) {
    uint32_t led = PIN('C', 13); // Note LED is active low
    enable_gpio_clock('C');
    setup_gpio(led, PUSH_PULL_OUTPUT);
    systick_init(CLOCK_SPEED / TICKS_PER_SEC); // Setup 1ms systick

    // 2 Hz software timer
    software_timer_t stimer = construct_stimer(TICKS_PER_SEC, 2, get_ticks(), PERIODIC_ST, calc_ticks_ff);

    // This would be a 2 second period software timer
    // software_timer_t stimer = construct_stimer(TICKS_PER_SEC, 2000, get_ticks(), PERIODIC_ST, calc_ticks_ft);

    bool led_state = false;
    while (true) {
        if (is_stimer_finished(&stimer, get_ticks())) {
            led_state = !led_state;
            write_gpio(led, led_state); 
        }
    }

    return 0;
}