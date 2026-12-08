/*
 * @file rcc.h
 *
 * Header file for reset and clock control
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#ifndef INC_RCC_H
#define INC_RCC_H

#include "error.h"

#define RCC_HSE_MHZ (8U)
#define MAX_VCO_OUTPUT_FREQ (432U)

/**
 * @brief Entry point for clock configuration
 *
 * Configure prescalers for PLL clock source and peripheral clocks.
 *
 * @param None
 */
error_e rcc_init(void);

#endif // !INC_RCC_H
