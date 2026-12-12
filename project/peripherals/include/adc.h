/*
 * @file adc.h
 *
 * Header file for ADC driver
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#ifndef INC_ADC_H
#define INC_ADC_H

#include "error_handler_task.h"
#include "mcu.h"
#include <stdint.h>

/**
 * @brief Check ADC_SR overrun status
 *
 * @return Overrun status (0 = No overrun, 1 = Overrun)
 */
uint8_t adc_check_overrun(void);

/**
 * @brief Check if conversion has started on the regualr channel
 *
 * @return Conversion status
 */
uint8_t adc_check_conversion_start(void);

/**
 * @brief Check if conversion is complete
 *
 * @return Conversion completion status
 */
uint8_t adc_check_conversion_end(void);

/**
 * @brief Check status of watchdog flag
 *
 * @return Return event ID enumeration for FreeRTOS Error Task Handler
 */
evt_id_e adc_check_awd_event(void);

void adc_init(void);
void ADC_IRQHandler(void);

#endif // !INC_ADC_H
