/*
 * @file rcc.c
 *
 * Source file for reset and clock control configuration
 */

#include "rcc.h"
#include "mcu.h"

static void rcc_CFGR_cfg(void) {}
static void rcc_PLLCFGR_cfg(void) {}

static void rcc_CR_cfg(void) {
  // Enable the HSE clock
  RCC->CR &= ~(1U << RCC_CR_HSEON_Pos);
  RCC->CR |= (1U << RCC_CR_HSEON_Pos);

  // Wait for the HSE clock to be ready
  while ((RCC->CR & RCC_CR_HSERDY) == 0U)
    ;

  // Enable the PLL clock
  RCC->CR &= ~(1U << RCC_CR_PLLON_Pos);
  RCC->CR |= (1U << RCC_CR_PLLON_Pos);

  // Wait for it to be ready
  while ((RCC->CR & RCC_CR_PLLRDY) == 0U)
    ;
}

error_e rcc_init(void) {
  rcc_CR_cfg();
  rcc_CFGR_cfg();
  rcc_PLLCFGR_cfg();

  return ERR_OK;
}
