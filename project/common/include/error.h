/*
 * @file error.h
 *
 * Error codes for logic failure during Nucleo hardware initialisation
 */

#ifndef ERROR_H
#define ERROR_H

typedef enum {
  ERR_OK = 0,
  ERR_FAIL_RCC,      // Reset and Clock Control
  ERR_FAIL_FLASH,    // Flash wait latency configuration
  ERR_FAIL_GPIO,     // GPIO peripheral configuration
  ERR_FAIL_FREERTOS, // FreeRTOS task failure
  ERR_FAIL_TIM2,     // TIM2 configuration error
} error_e;

#endif // !ERROR_H
