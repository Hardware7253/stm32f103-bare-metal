#include "rcc.h"
#include "bit.h"

#define FLASH_ACR *((uint32_t*) 0x40022000)

// Wait for a flag in the CR register to be set
static void wait_for_flag(uint8_t bit) {
    while ((RCC->CR & BIT(bit)) == 0) {
        continue;
    }
}

// Setup system and peripherals clocks
void configure_clocks(clock_config_t* clock_config, uint8_t target_sysclk_mhz) {

    // Set flash latency for target sysclk
    if (target_sysclk_mhz <= 24) {
        // Do nothing this is the default configuration
    } else if (target_sysclk_mhz <= 48) {
        FLASH_ACR |= BIT(0);
    } else if (target_sysclk_mhz <= 72) {
        FLASH_ACR |= BIT(1);
    } else {
        return; 
    }

    // Set peripheral clocks
    RCC->CFGR |= clock_config->adc_pre << 14;
    RCC->CFGR |= clock_config->pre_1 << 8;
    RCC->CFGR |= clock_config->pre_2 << 11;
    RCC->CFGR |= clock_config->h_pre << 4;
    

    if (clock_config->use_hse) {
        RCC->CR |= BIT(16); // Enable HSE
        wait_for_flag(17); // Wait for HSE to be ready


        if (clock_config->use_pll) {
            RCC->CFGR |= BIT(16); // Set PLL source to HSE

            // Divide HSE
            if (clock_config->div_hse) {
                RCC->CFGR |= BIT(17); 
            }
        } else {
            RCC->CFGR |= BIT(0); // Use HSE as SYSCLK
        }
    }

    if (clock_config->use_pll) {
        RCC->CFGR |= clock_config->pll_mul << 18;

        RCC->CR |= BIT(24); // Enable PLL 
        wait_for_flag(25); // Wait for PLL to be ready

        RCC->CFGR |= BIT(1); // Use PLL as SYSCLK

        // Enable MCO for PLL / 2
        // RCC->CFGR |= (7 << 24);
    }
}