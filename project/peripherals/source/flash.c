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

  return ERR_OK;
}
