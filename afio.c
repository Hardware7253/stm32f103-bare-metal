#include "afio.h"
#include "rcc.h"

inline void enable_afio_clock(void) {
    RCC->APB2ENR |= 1; // Enable AFIO
}