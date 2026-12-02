/*
 * @file rcc.h
 *
 * Header file for reset and clock control
 */

#ifndef RCC_H
#define RCC_H

#include "error.h"

#define RCC_HSE_MHZ (8U)
#define MAX_VCO_OUTPUT_FREQ (432U)

error_e rcc_init(void);

#endif // !RCC_H
