/*
 * @file flash.c
 *
 * Section 3.4 Reference Manual
 * In order to correctly read data from flash memory, the number of wait states must be correctly programmed inside
 * FLASH_ACR register according to the the HCLK (Hardware Clock) speed and supply voltage of the device.
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#include "flash.h"
#include "error.h"
#include "mcu.h"

/**
 * @brief Configure flash wait states
 *
 * @param None
 * @return None
 */
static void flash_wait_states_cfg(void) {
  FLASH->ACR &= ~(15U << FLASH_ACR_LATENCY_Pos);
  FLASH->ACR |= (5U << FLASH_ACR_LATENCY_Pos); // 5 wait states for CPU frequency of 180 MHz

  FLASH->ACR &= ~(1U << FLASH_ACR_PRFTEN_Pos); // Prefetch enable
  FLASH->ACR |= (1U << FLASH_ACR_PRFTEN_Pos);

  FLASH->ACR &= ~(1U << FLASH_ACR_DCEN_Pos); // Data cache enable
  FLASH->ACR |= (1U << FLASH_ACR_DCEN_Pos);

  FLASH->ACR &= ~(1U << FLASH_ACR_ICEN_Pos); // Instruction cache enable
  FLASH->ACR |= (1U << FLASH_ACR_ICEN_Pos);
}

/**
 * @brief Check configured states
 *
 * @param None
 * @return error_e Flag state
 */
static error_e flash_wait_states_check(void) {
  if (((FLASH->ACR & FLASH_ACR_LATENCY) >> FLASH_ACR_LATENCY_Pos) != 5) {
    return ERR_FAIL_FLASH;
  }

  if (((FLASH->ACR & FLASH_ACR_PRFTEN) >> FLASH_ACR_PRFTEN_Pos) != 1) {
    return ERR_FAIL_FLASH;
  }

  if (((FLASH->ACR & FLASH_ACR_DCEN) >> FLASH_ACR_DCEN_Pos) != 1) {
    return ERR_FAIL_FLASH;
  }

  if (((FLASH->ACR & FLASH_ACR_ICEN) >> FLASH_ACR_ICEN_Pos) != 1) {
    return ERR_FAIL_FLASH;
  }

  return ERR_OK;
}

error_e flash_wait_states_init(void) {
  flash_wait_states_cfg();
  error_e ret = flash_wait_states_check();
  if (ret != ERR_OK) {
    return ERR_FAIL_FLASH;
  }
  return ERR_OK;
}
