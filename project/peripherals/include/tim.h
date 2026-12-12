/*
 * @file tim.h
 *
 * Header file for timer driver
 *
 * @author techmo-san
 * @date 8th December, 2026
 */

#ifndef INC_TIM_H
#define INC_TIM_H

#include "error.h"
#include "mcu.h"
#include <stdint.h>

#define PSC_VAL (44999U) // Prescaler value for timer count generation
#define ARR_VAL (1999U)  // Counter value for timer to count to

error_e tim_2_init(void);

#endif // !INC_TIM_H
