//  https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=99

#ifndef RCC_H 
#define RCC_H 

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    volatile uint32_t CR, CFGR, CIR, APB2RSTR, APB1RSTR, AHBENR, APB2ENR, APB1ENR, BDCR, CSR;
} rcc_t;

#define RCC ((rcc_t*) 0x40021000)

typedef enum {
    PLL_2X = 0,
    PLL_3X,
    PLL_4X,
    PLL_5X,
    PLL_6X,
    PLL_7X,
    PLL_8X,
    PLL_9X,
    PLL_10X,
    PLL_11X,
    PLL_12X,
    PLL_13X,
    PLL_14X,
    PLL_15X,
    PLL_16X
} pll_mul_t;

typedef enum {
    PCLK2_DIV2 = 0,
    PCLK2_DIV4,
    PCLK2_DIV6,
    PCLK2_DIV8,
} adc_pre_t;

// Type for PRE1 and PRE2 prescaler
typedef enum {
    HCLK_DIV1 = 3,
    HCLK_DIV2,
    HCLK_DIV4,
    HCLK_DIV8,
    HCLK_DIV16,
} pre_t;

// Type for AHB prescaler
typedef enum {
    SYSCLK_DIV1 = 7,
    SYSCLK_DIV2,
    SYSCLK_DIV4,
    SYSCLK_DIV8,
    SYSCLK_DIV16,
    SYSCLK_DIV32,
    SYSCLK_DIV64,
    SYSCLK_DIV128,
    SYSCLK_DIV256,
    SYSCLK_DIV512
} h_pre_t;

typedef struct {
    bool use_hse;

    bool use_pll;
    bool div_hse; // If true HSE will be divided by two before being multiplied by the PLL

    pll_mul_t pll_mul;
    adc_pre_t adc_pre;
    pre_t pre_1;
    pre_t pre_2;
    h_pre_t h_pre;
} clock_config_t;

void configure_clocks(clock_config_t* clock_config, uint8_t target_mhz);

#endif