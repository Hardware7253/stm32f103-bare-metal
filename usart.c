#include "usart.h"
#include "rcc.h"
#include "bit.h"
#include "afio.h"

#include <math.h>

// Enables the clock for the specified USART channel and returns the peripherals memory start address
// The user is responsible for ensuring the baud rate is possible with their clock setup
usart_t* usart_init(int channel, usart_remap_t remap, uint64_t clock_speed, uint32_t baud_rate) {

    // Enable usart clock and get the correct peripheral struct
    usart_t* usart;
    switch (channel) {
        case 1:
            usart = USART1;
            RCC->APB2ENR |= BIT(14);
            break;
        case 2:
            usart = USART2;
            RCC->APB1ENR |= BIT(17);
            break;
        case 3:
            usart = USART3;
            RCC->APB1ENR |= BIT(18);
            break;
        default:
            return 0;
    }

    AFIO->MAPR |= remap << (channel + 1);
    usart->CR1 |= BIT(13) | BIT(3) | BIT(2); // Set UE, TE, and RE


    // Floating point math here will be slow, but it only needs to be run at startup
    float prescaler = (float)(clock_speed / 16) / (float)baud_rate; // See P798 of RM0008
    uint16_t mantissa = (uint16_t)prescaler;
    uint8_t fraction = (uint8_t)round((prescaler - (float)mantissa) * 16.0);
    if (fraction > 15) {
        mantissa += 1;
        fraction = 0;
    }

    usart->BRR = (mantissa << 4) | fraction;
    // usart->BRR = (480 << 4);

    return usart;
}

// Return true if usart status register RXNE bit is set
inline bool usart_read_ready(usart_t* usart) {
    return (usart->SR & BIT(5));
}

// Reads a byte from the usart data register
inline uint8_t usart_read_byte(usart_t* usart) {
    return (uint8_t)usart->DR;
}

// Writes to the usart data register and waits for the transmission complete flag to be set
void usart_write_byte(usart_t* usart, uint8_t dat) {
    usart->DR = dat;
    while (!(usart->SR & BIT(6))) {
        (void)0;
    }
}

// Writes a buffer over usart
void usart_write_buf(usart_t* usart, void* buf, size_t buf_len) {
    for (size_t i = 0; i < buf_len; i++) {
        uint8_t byte = ((uint8_t*)buf)[i];
        usart_write_byte(usart, byte);
    }
}