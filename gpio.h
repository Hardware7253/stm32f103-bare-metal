#ifndef GPIO_H 
#define GPIO_H 

#include <stdint.h>
#include <stdbool.h>

#define BANK_NO(bank) (bank - 'A')

// Encode a pin and it's bank into one 32 bit integer
#define PIN(bank, num) ((0x40010800 + (BANK_NO(bank) << 10)) | num)

// Recover the pin number of a pin
#define PIN_NO(pin) (pin & 0xFF)


typedef enum {
    ANALOG_INPUT,
    FLOATING_INPUT,
    PULL_DOWN_INPUT,
    PULL_UP_INPUT,
    PUSH_PULL_OUTPUT,
    OPEN_DRAIN_OUTPUT,
    ALTERNATE_PUSH_PULL_OUTPUT,
    ALTERNATE_OPEN_DRAIN_OUTPUT,
} user_pin_mode_t;

void enable_gpio_clock(char bank);
void setup_gpio(uint32_t pin, user_pin_mode_t mode);
void write_gpio(uint32_t pin, bool val);

#endif
