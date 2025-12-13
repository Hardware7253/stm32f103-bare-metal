// https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=183

#ifndef AFIO_H 
#define AFIO_H 

#include <stdint.h>

typedef struct {
    volatile uint32_t EVCR, MAPR, EXTICR1, EXTICR2, EXTICR3, EXTICR4, MAPR2;
} afio_t;

#define AFIO ((afio_t*) 0x40010000)

void enable_afio_clock(void);

#endif