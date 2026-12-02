/*
 * @file flash.c
 *
 * Section 3.4 Reference Manual
 * In order to correctly read data from flash memory, the number of wait states must be correctly programmed inside
 * FLASH_ACR register according to the the HCLK (Hardware Clock) speed and supply voltage of the device.
 */

#include "flash.h"
#include "mcu.h"

error_e flash_wait_states_cfg(void) {
  FLASH->ACR &= ~(15U << FLASH_ACR_LATENCY_Pos);
  FLASH->ACR |= (5U << FLASH_ACR_LATENCY_Pos); // 5 wait states for CPU frequency of 180 MHz

  FLASH->ACR &= ~(1U << FLASH_ACR_PRFTEN_Pos); // Prefetch enable
  FLASH->ACR |= (1U << FLASH_ACR_PRFTEN_Pos);

  FLASH->ACR &= ~(1U << FLASH_ACR_DCEN_Pos); // Data cache enable
  FLASH->ACR |= (1U << FLASH_ACR_DCEN_Pos);

  FLASH->ACR &= ~(1U << FLASH_ACR_ICEN_Pos); // Instruction cache enable
  FLASH->ACR |= (1U << FLASH_ACR_ICEN_Pos);

  return ERR_OK;
}
