#ifndef SYSTICK_H 
#define SYSTICK_H 

#include <stdint.h>


typedef struct {
    volatile uint32_t CSR, RVR, CVR, CALIB;
} systick_t;

#define SYSTICK ((systick_t*) 0xE000E010)

void systick_init(uint32_t clocks_per_tick);
void systick_isr(void);
uint32_t get_ticks(void);

#endif