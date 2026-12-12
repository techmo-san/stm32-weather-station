/*
 * @file int_temp.c
 *
 * Source file for internal temperature sensor
 *
 * @author techmo-san
 * @date 11th December, 2026
 */

#include "int_temp.h"
#include "mcu.h"
#include <stdint.h>

float temp_to_analog(float temp) {
  float v_sense = 0.0F;
  v_sense = ((temp - 25.0F) * AVG_SLOPE) + V_25;

  return v_sense; // Return the V_SENSE at the desired temperature
}

void adc_AWD_TR_update(void) {
  float v_sense_low = temp_to_analog(INT_THRESH_LOW);
  float v_sense_high = temp_to_analog(INT_THRESH_HIGH);
  uint32_t adc_ltr_val = (uint32_t) floorf((v_sense_low / V_DDA) * 4095.0F);
  uint32_t adc_htr_val = (uint32_t) ceilf((v_sense_high / V_DDA) * 4095.0F);

  // Clear the higher and lower threshold registers
  ADC1->HTR &= ~(4095U << ADC_HTR_HT_Pos);
  ADC1->LTR &= ~(4095U << ADC_LTR_LT_Pos);

  // Set the thresholds
  ADC1->HTR |= (adc_htr_val << ADC_HTR_HT_Pos);
  ADC1->LTR |= (adc_ltr_val << ADC_LTR_LT_Pos);
}
