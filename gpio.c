#include "gpio.h"
#include "bit.h"
#include "rcc.h"

// GPIO register descriptions: https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=171
// Port bit configuration table: https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=161

typedef struct {
    volatile uint32_t CRL, CRH, IDR, ODR, BSRR, BRR, LCKR;
} gpio_t;

enum pin_input_config {
    ANALOG = 0,
    FLOATING,
    PUD, // Pull up / pull down
} input_pin_config_t;

enum pin_output_config {
    PUSH_PULL = 0,
    OPEN_DRAIN,
    ALTERNATE_PUSH_PULL,
    ALTERNATE_OPEN_DRAIN,
} output_pin_config_t;

enum output_mode {
    OUTPUT_MODE_10 = 1, // Max speed 10 MHz
    OUTPUT_MODE_2, // Max speed 2 MHz
    OUTPUT_MODE_50, // Max speed 50 MHz
};

// Not easily user settable for now
#define OUTPUT_SPEED OUTPUT_MODE_2

// Enables clocking of the specified gpio bank
void enable_gpio_clock(char bank) {
    RCC->APB2ENR |= (1 << ((uint32_t)BANK_NO(bank) + 2));
}

// Sets control registers for a gpio pin
void setup_gpio(uint32_t pin, user_pin_mode_t mode) {
    gpio_t *gpio = (gpio_t*)(pin & 0xFFFFFF00);
    uint8_t pin_no = PIN_NO(pin);

    uint8_t control_register_val; // Group CNF and MODE bits for CRL/CRH

    switch (mode) {
        case ANALOG_INPUT:
            control_register_val = ANALOG << 2;
            break;
        case FLOATING_INPUT:
            control_register_val = FLOATING << 2;
            break;
        case PULL_DOWN_INPUT:
            control_register_val = PUD << 2;
            gpio->BRR = BIT(pin_no); // Reset ODR bit corresponding to this pin
            break;
        case PULL_UP_INPUT:
            control_register_val = PUD << 2;
            gpio->BSRR = BIT(pin_no); // Set ODR bit corresponding to this pin
            break;
        case PUSH_PULL_OUTPUT:
            control_register_val = (PUSH_PULL << 2) | OUTPUT_SPEED;
            break;
        case OPEN_DRAIN_OUTPUT:
            control_register_val = (OPEN_DRAIN << 2) | OUTPUT_SPEED;
            break;
        case ALTERNATE_PUSH_PULL_OUTPUT:
            control_register_val = (ALTERNATE_PUSH_PULL << 2) | OUTPUT_SPEED;
            break;
        case ALTERNATE_OPEN_DRAIN_OUTPUT:
            control_register_val = (ALTERNATE_OPEN_DRAIN << 2) | OUTPUT_SPEED;
            break;
        default:
            control_register_val = FLOATING << 2;
    }

    // Shift pin number down to bit shifting works for gpio in high control register
    volatile uint32_t* cr_ptr = &gpio->CRL;
    if (pin_no > 7) {
        pin_no -= 8;
        cr_ptr = &gpio->CRH;
    }

    uint8_t shift_val = pin_no << 2;

    *cr_ptr &= 0xFFFFFFFF  ^ (0x0F << shift_val); // Reset CNFy and MODEy
    *cr_ptr |= control_register_val << shift_val; // Write CNFy and MODEy
}

// Writes to a gpio pin by setting the BSRR register
inline void write_gpio(uint32_t pin, bool val) {
    gpio_t *gpio = (gpio_t*)(pin & 0xFFFFFF00);
    gpio->BSRR = val ? BIT(PIN_NO(pin)) :  BIT(PIN_NO(pin)) << 16;
}