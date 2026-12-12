/*
 * @file adc.c
 *
 * Source file for ADC driver
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#include "adc.h"
#include "error_handler_task.h"
#include "int_temp.h"
#include "stm32f446xx.h"

/**
 * To-Do:
 * - Set DMA = 1 or EOCS = 1
 * - Check EOC bit -> 1 (Conversion complete)
 * - Check analog watchdog flag (AWD) if threshold has been crossed
 * - Watchdog interrupt code
 * - Overrun interrupt code
 */

static void adc_CR1_cfg(void) {
  // Disable overrun interrupt
  ADC1->CR1 &= ~(1U << ADC_CR1_OVRIE_Pos);

  // Setup conversion resolution to 12 bits
  ADC1->CR1 &= ~(3U << ADC_CR1_RES_Pos);

  /*********************
   * Watchdog settings *
   *********************/
  ADC1->CR1 |= (1U << ADC_CR1_AWDEN_Pos);  // Enable watchdog on regular channels
  ADC1->CR1 |= (1U << ADC_CR1_AWDSGL_Pos); // Enable watchdog on single channel
  ADC1->CR1 |= (1U << ADC_CR1_AWDIE_Pos);  // Enable watchdog interrupt

  ADC1->CR1 |= (18U << ADC_CR1_AWDCH_Pos); // Select channel 18 (Temperature Sensor) for watchdog

  // Disable discontinuous mode on regular channels
  // Perform conversion for all channels with a single trigger
  ADC1->CR1 &= ~(1U << ADC_CR1_DISCEN_Pos);

  // Disable automated injected group conversion
  ADC1->CR1 &= ~(1U << ADC_CR1_JAUTO_Pos);

  // Enable scan mode for group conversions
  ADC1->CR1 |= (1U << ADC_CR1_SCAN_Pos);
}

static void adc_CR2_cfg(void) {
  // Disable continuous conversion
  ADC1->CR2 &= ~(1U << ADC_CR2_CONT_Pos);

  // Disable DMA (Direct Memory Access)
  ADC1->CR2 &= ~(1U << ADC_CR2_DMA_Pos);

  // Disable continuous DMA requests
  ADC1->CR2 &= ~(1U << ADC_CR2_DDS_Pos);

  // Enable EOC bit to be set for each conversion (here, after every sensor)
  ADC1->CR2 |= (1U << ADC_CR2_EOCS_Pos);

  // Set right-alignment of register data
  ADC1->CR2 &= ~(1U << ADC_CR2_ALIGN_Pos);

  // Enable external trigger (here, TIM2 TRGO)
  ADC1->CR2 |= (6U << ADC_CR2_EXTSEL_Pos);

  // Enable external trigger detection on rising edge
  ADC1->CR2 |= (1U << ADC_CR2_EXTEN_Pos);

  // Enable ADC
  ADC1->CR2 |= (1U << ADC_CR2_ADON_Pos);

  // Disable the regular channel conversion
  ADC1->CR2 &= ~(1U << ADC_CR2_SWSTART_Pos);
}

static void adc_CCR_cfg(void) {
  // Enable temperature sensor and VREFINT
  ADC->CCR |= (1U << ADC_CCR_TSVREFE_Pos);

  // Disable VBAT
  ADC->CCR &= ~(1U << ADC_CCR_VBATE_Pos);

  /**
   * Downscale ADC1 clock speed (Max. 36 MHz)
   * ADC1 Prescaler = 4 (22.5 MHz)
   */
  ADC->CCR |= (1U << ADC_CCR_ADCPRE_Pos);

  // Disable multi-ADC mode
  ADC->CCR &= ~(3U << ADC_CCR_DMA_Pos);    // Disable DMA for multi-ADC
  ADC->CCR &= ~(1U << ADC_CCR_DDS_Pos);    // Disable DDS for multi-ADC
  ADC->CCR &= ~(31U << ADC_CCR_MULTI_Pos); // Disable multi-ADC altogether
}

static void adc_SMPR1_cfg(void) {
  /**
   * Explanation:
   * ADC1 Clock Speed = 22.5 MHz -> 44.444 ns
   * Sampling time for temperature sensor = 10 us = 10000 ns
   * Sampling cycles needed = 10000 / 44.444 = 225 cycles
   *
   * Sampling time selection:
   * 144 cycles -> 144 * 44.444 ns = 6.4 us (<10 us not enough)
   * 480 cycles -> 480 * 44.444 ns = 21.33 us (>10us)
   *
   * Higher sampling time means more room for capacitor to reach its
   * saturation voltage which can be used for sensor reading
   */

  // Setup 480 sampling cycles for internal temperature sensor
  ADC1->SMPR1 |= (0b111 << ADC_SMPR1_SMP18_Pos);
}

static void adc_SQR3_cfg(void) {
  // Setup internal temperature sensor measurement as first in sequene
  ADC1->SQR3 &= ~(0b11111 << ADC_SQR3_SQ1_Pos); // Clear
  ADC1->SQR3 |= (18U << ADC_SQR3_SQ1_Pos);      // Channel 18
}

void adc_init(void) {
  /**
   * Enable the ADC 1 clock
   * Temperature sensor is only available on master ADC1 peripheral
   */
  RCC->APB2ENR |= (1U << RCC_APB2ENR_ADC1EN_Pos);

  adc_CR1_cfg();
  adc_CCR_cfg();
  adc_SMPR1_cfg();
  adc_AWD_TR_update();
  adc_SQR3_cfg();
  adc_CR2_cfg();

  NVIC_SetPriority(ADC_IRQn, 5);
  NVIC_EnableIRQ(ADC_IRQn);
}

void ADC_IRQHandler(void) {
  // Dummy variable
  uint32_t temp_val_unused = 0;

  if ((ADC1->SR & (1U << ADC_SR_AWD_Pos)) != 0) {
    ErrorHandlerSendMsgFromISR(EVT_AWD);
    temp_val_unused = ADC1->DR;
  }

  // Clear the AWD register flag
  ADC1->SR &= ~(1U << ADC_SR_AWD_Pos);

  // Clear the overrun flag
  ADC1->SR &= ~(1U << ADC_SR_OVR_Pos);
}

uint8_t adc_check_overrun(void) {
  if ((ADC1->SR & (1U << ADC_SR_OVR_Pos)) != 0) {
    return 1; // Overrun has occurred
  }

  return 0; // No overrun
}

uint8_t adc_check_conversion_start(void) {
  if ((ADC1->SR & (1U << ADC_SR_STRT_Pos)) != 0) {
    return 1; // Regular conversion has started
  }

  return 0; // No regular channel conversion has started
}

uint8_t adc_check_conversion_end(void) {
  if ((ADC1->SR & (1U << ADC_SR_EOC_Pos)) != 0) {
    return 1; // Conversion completed
  }

  return 0; // Conversion not complete
}

evt_id_e adc_check_awd_event(void) {
  evt_id_e id = EVT_OK;

  if ((ADC1->SR & (1U << ADC_SR_AWD_Pos)) != 0) {
    id = EVT_AWD;
  }

  // Send watchdog event alert to error handler task
  ErrorHandlerSendMsg(id);
  return id;
}
