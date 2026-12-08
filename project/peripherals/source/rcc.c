/*
 * @file rcc.c
 *
 * Source file for reset and clock control configuration
 */

#include "rcc.h"
#include "mcu.h"

/**
 * @brief Configure the clock register for PLL clock source
 *
 * @param None
 * @return None
 */
static void rcc_PLLCFGR_cfg(void) {
  uint16_t PLLM = 8U;
  uint16_t PLLN = 360U;
  // uint16_t PLLP = 2U;

  // Formulae to calculate the PLL clock factors
  // uint16_t vco_input_freq = RCC_HSE_MHZ / PLLM;     // 1 MHz
  // uint16_t vco_output_freq = vco_input_freq * PLLN; // 360 MHz
  // uint16_t pllp_freq = vco_output_freq / PLLP;      // 180 MHz

  // PLLM Configuration
  RCC->PLLCFGR &= ~(63U << RCC_PLLCFGR_PLLM_Pos); // Writing 000 000 to all the bits of the register
  RCC->PLLCFGR |= (PLLM << RCC_PLLCFGR_PLLM_Pos); // Writing factor 8 into the register field

  // PLLN Configuration
  RCC->PLLCFGR &= ~(511U << RCC_PLLCFGR_PLLN_Pos); // Writing 0000 0000 0 to all the bits of PLLN register field
  RCC->PLLCFGR |= (PLLN << RCC_PLLCFGR_PLLN_Pos);  // Writing 360 into the register field

  // PLLP Configuration
  RCC->PLLCFGR &= ~(3U << RCC_PLLCFGR_PLLP_Pos); // Setting the register field to 00 for the factor of 2

  // PLLSRC: HSE Clock as PLL Source
  RCC->PLLCFGR &= ~(1U << RCC_PLLCFGR_PLLSRC_Pos); // Reset or HSI as clock source
  RCC->PLLCFGR |= (1U << RCC_PLLCFGR_PLLSRC_Pos);  // Set HSE as clock source
}

/**
 * @brief Configure the clock register RCC_CFGR
 *
 * @param None
 * @return None
 */
static void rcc_CFGR_cfg(void) {
  // Not dividing the system clock, using 180 MHz
  RCC->CFGR &= ~(15U << RCC_CFGR_HPRE_Pos); // Resetting register field by value 0000

  // Setting up APB1 Prescaler
  RCC->CFGR &= ~(7U << RCC_CFGR_PPRE1_Pos); // Reset
  RCC->CFGR |= (5U << RCC_CFGR_PPRE1_Pos);  // Setting the APB1 prescaler to 4 -> 45 MHz

  // Setting up APB2 Prescaler
  RCC->CFGR &= ~(7U << RCC_CFGR_PPRE2_Pos); // Reset
  RCC->CFGR |= (4U << RCC_CFGR_PPRE2_Pos);  // Setting the APB1 prescaler to 2 -> 90 MHz
}

/**
 * @brief Configure the clock register RCC_CR
 *
 * @param None
 * @return None
 */
static void rcc_CR_cfg(void) {
  // Enable the HSE clock
  RCC->CR &= ~(1U << RCC_CR_HSEON_Pos);
  RCC->CR |= (1U << RCC_CR_HSEON_Pos);

  // Wait for the HSE clock to be ready
  while ((RCC->CR & RCC_CR_HSERDY) == 0U)
    ;

  // Disable the PLL clock
  RCC->CR &= ~(1U << RCC_CR_PLLON_Pos);

  // Peripheral bus clock configuration
  rcc_CFGR_cfg();

  // PLL clock configuration
  rcc_PLLCFGR_cfg();

  // Enable the PLL clock
  RCC->CR |= (1U << RCC_CR_PLLON_Pos);

  // Wait for it to be ready
  while ((RCC->CR & RCC_CR_PLLRDY) == 0U)
    ;

  // Set up PLLP as the clock source
  RCC->CFGR &= ~(1U << RCC_CFGR_SW_Pos);
  RCC->CFGR |= (2U << RCC_CFGR_SW_Pos);

  // Wait until PLLP clock source switch status is ready
  while (((RCC->CFGR & RCC_CFGR_SWS) >> RCC_CFGR_SWS_Pos) != 2)
    ;
}

/**
 * @brief Check the clock speeds for bus peripherals and system clock based on configured params
 *
 * @param None
 * @return error_e Error flag
 */
static error_e rcc_check_clock_speeds(void) {
  uint32_t pllm = (RCC->PLLCFGR & RCC_PLLCFGR_PLLM) >> RCC_PLLCFGR_PLLM_Pos;
  uint32_t plln = (RCC->PLLCFGR & RCC_PLLCFGR_PLLN) >> RCC_PLLCFGR_PLLN_Pos;
  uint32_t pllp = (((RCC->PLLCFGR & RCC_PLLCFGR_PLLP) >> RCC_PLLCFGR_PLLP_Pos) + 1U) * 2U;
  uint32_t apb1_reg = (RCC->CFGR & RCC_CFGR_PPRE1) >> RCC_CFGR_PPRE1_Pos; // Get the register values
  uint32_t apb2_reg = (RCC->CFGR & RCC_CFGR_PPRE2) >> RCC_CFGR_PPRE2_Pos;
  uint32_t apb1_prescaler = 1U;
  uint32_t apb2_prescaler = 1U;

  // Check prescaler value based on the saved register value
  switch (apb1_reg) {
  case 0U:
    apb1_prescaler = 1U;
    break;
  case 4U:
    apb1_prescaler = 2U;
    break;
  case 5U:
    apb1_prescaler = 4U;
    break;
  case 6U:
    apb1_prescaler = 8U;
    break;
  case 7U:
    apb1_prescaler = 16U;
    break;
  }

  // Check prescaler value based on the saved register value
  switch (apb2_reg) {
  case 0U:
    apb2_prescaler = 1U;
    break;
  case 4U:
    apb2_prescaler = 2U;
    break;
  case 5U:
    apb2_prescaler = 4U;
    break;
  case 6U:
    apb2_prescaler = 8U;
    break;
  case 7U:
    apb2_prescaler = 16U;
    break;
  }

  uint32_t pll_freq = (RCC_HSE_MHZ * plln) / pllm;
  uint32_t pllp_freq = pll_freq / pllp;
  uint32_t apb1_freq = pllp_freq / apb1_prescaler;
  uint32_t apb2_freq = pllp_freq / apb2_prescaler;

  if (pllp_freq != 180) {
    return ERR_FAIL_RCC;
  }

  if (apb1_freq != 45) {
    return ERR_FAIL_RCC;
  }

  if (apb2_freq != 90) {
    return ERR_FAIL_RCC;
  }

  return ERR_OK;
}

error_e rcc_init(void) {
  rcc_CR_cfg();
  error_e ret = rcc_check_clock_speeds();
  if (ret != ERR_OK) {
    return ret;
  }

  // After configuring clock speed, update the CMSIS core clock speed
  SystemCoreClockUpdate();
  return ERR_OK;
}
