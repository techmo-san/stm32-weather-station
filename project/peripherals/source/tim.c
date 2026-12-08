/*
 * @file tim.c
 *
 * Source file for timer driver
 *
 * @author techmo-san
 * @date 8th December, 2026
 */

#include "tim.h"
#include "error.h"
#include "mcu.h"
#include <stdint.h>

/**
 * Initialise the general purpose timer TIM2 to trigger analog to
 * digital conversion for internal temperature sensor at 1 Hz.
 *
 * Configuration steps:
 * 1. Enable TIM2 clock
 * 2. Set pre-scaler and auto-reload register
 * 3. Configure Master Mode Selection (MMS) to use update event as trigger output
 * 4. Force an update event to reload prescaler immediately
 * 5. Enable TIM2 counter
 */

static void tim_2_cfg(void);
static error_e tim_2_cfg_check(void);

error_e tim_2_init(void) {
  // APB1 Prescaler = 4
  // APB2 Prescaler = 2

  // Enable APB1 TIM2 clock
  RCC->APB1ENR |= (1U << RCC_APB1ENR_TIM2EN_Pos);

  // Configure the TIM2 registers
  tim_2_cfg();
  error_e ret = tim_2_cfg_check();
  if (ret != ERR_OK) {
    return ret;
  }

  return ERR_OK;
}

static void tim_2_cfg(void) {
  // Enable update event
  TIM2->CR1 &= ~(1U << TIM_CR1_UDIS_Pos);

  // Generate update interrupt only on counter overflow/underflow
  TIM2->CR1 |= (1U << TIM_CR1_URS_Pos);

  // Enabling continuous count generation
  TIM2->CR1 &= ~(1U << TIM_CR1_OPM_Pos);

  // Using timer in upcount mode
  TIM2->CR1 &= ~(1U << TIM_CR1_DIR_Pos);

  // Setup edge aligned counting
  TIM2->CR1 &= ~(3U << TIM_CR1_CMS_Pos);

  // Enable auto-reload preload
  TIM2->CR1 |= (1U << TIM_CR1_ARPE_Pos);

  // Disable clock division factor
  TIM2->CR1 &= ~(3U << TIM_CR1_CKD_Pos);

  // Reset CR2 register and select update event (here, counter overflow) as trigger
  TIM2->CR2 = (2U << TIM_CR2_MMS_Pos);

  /**
   * Set internal clock prescaler divisor number
   *
   * TIM2 Clock Speed = 90 MHz (2 * APB1 Speed, because APB1 prescaler is 4)
   * PSC = 44999
   *
   * Count = 90 MHz / (PSC + 1) = 2000 Hz
   */
  TIM2->PSC &= ~(65535U << TIM_PSC_PSC_Pos);
  TIM2->PSC |= (PSC_VAL << TIM_PSC_PSC_Pos);

  /**
   * Set the amount of counts (here, ARR + 1 = 2000)
   *
   * At frequency of 2000 Hz -> 2000 ticks will be counted.
   * A single period of count will take 1 second.
   */
  TIM2->ARR &= ~(65535U << TIM_ARR_ARR_Pos);
  TIM2->ARR |= (ARR_VAL << TIM_ARR_ARR_Pos);

  // Reinitialise counter and have the configured settings take effect immediately
  TIM2->EGR |= (1U << TIM_EGR_UG_Pos);

  // Enable timer counter
  TIM2->CR1 |= (1U << TIM_CR1_CEN_Pos);
}

static error_e tim_2_cfg_check(void) {
  uint32_t tim_2_prescaler;
  uint32_t tim_2_count;

  tim_2_prescaler = TIM2->PSC >> TIM_PSC_PSC_Pos;
  tim_2_count = (TIM2->ARR & 65535U) >> TIM_ARR_ARR_Pos;

  if (tim_2_prescaler != PSC_VAL) {
    return ERR_FAIL_TIM2;
  }

  if (tim_2_count != ARR_VAL) {
    return ERR_FAIL_TIM2;
  }

  return ERR_OK;
}
