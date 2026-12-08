/*
 * @file flash.h
 *
 * Section 3.4 Reference Manual
 * In order to correctly read data from flash memory, the number of wait states must be correctly programmed inside
 * FLASH_ACR register according to the the HCLK (Hardware Clock) speed and supply voltage of the device.
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#ifndef INC_FLASH_H
#define INC_FLASH_H

#include "error.h"

/**
 * @brief Configure the flash wait states based on HCLK speed
 *
 * @return error_e type code
 */
error_e flash_wait_states_init(void);

#endif // !INC_FLASH_H
