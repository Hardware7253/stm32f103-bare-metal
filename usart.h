// https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=818
// Contains functiuons for using the usart peripheral for basic uart communication

#ifndef USART_H
#define USART_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    volatile uint32_t SR, DR, BRR, CR1, CR2, CR3, GTPR;
} usart_t;

typedef enum {
    // For USART 1 and USART 2
    NO_REMAP = 0,
    REMAP = 1, 

    // For USART3 
    PARTIAL_REMAP = 1, 
    FULL_REMAP = 3, 
    
} usart_remap_t;

#define USART1 ((usart_t*) 0x40013800)
#define USART2 ((usart_t*) 0x40004400)
#define USART3 ((usart_t*) 0x40004800)

usart_t* usart_init(int channel, usart_remap_t remap, uint64_t clock_speed, uint32_t baud_rate);
bool usart_read_ready(usart_t* usart);
uint8_t usart_read_byte(usart_t* usart);
void usart_write_byte(usart_t* usart, uint8_t dat);
void usart_write_buf(usart_t* usart, void* buf, size_t buf_len);

#endif