/*
 * @file int_temp.h
 *
 * Header file for internal temperature sensor
 *
 * @author techmo-san
 * @date 11th December, 2026
 */

#ifndef INC_INT_TEMP_H
#define INC_INT_TEMP_H

#include <math.h>
#include <stdint.h>

#define V_25 (0.76F)        // Volts (V)
#define V_DDA (3.3F)        // Volts (V)
#define AVG_SLOPE (0.0025F) // V/°C

// AWD thresholds
#define INT_THRESH_HIGH (10.0F) // °C
#define INT_THRESH_LOW (5.0F)   // °C

float temp_to_analog(float temp);
void adc_AWD_TR_update(void);

#endif // !INC_INT_TEMP_H
