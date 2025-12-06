#include "systick.h"
#include "rcc.h"

static volatile uint32_t ticks = 0;

void systick_init(uint32_t clocks_per_tick) {
    SYSTICK->CSR |= 7; // Enable
    SYSTICK->RVR = clocks_per_tick - 1;
    SYSTICK->CVR = 0;
}


void systick_isr(void) {
    ticks++;
    (void)ticks;
}

uint32_t get_ticks(void) {
    return ticks;
}