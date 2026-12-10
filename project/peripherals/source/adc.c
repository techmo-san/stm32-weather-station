/*
 * @file adc.c
 *
 * Source file for ADC driver
 *
 * @author techmo-san
 * @date 7th December, 2026
 */

#include "adc.h"
#include "stm32f446xx.h"

static void adc_cfg(void) {
  /**
   * Using the DMA (data management) request
   */

  /**
   * To-Do:
   * - Check overrun detection
   * - Set DMA = 1 or EOCS = 1
   * - Check STRT
   * - Check EOC bit -> 1 (Conversion complete)
   * - Check analog watchdog flag (AWD) if threshold has been crossed
   */
}

static void adc_CR1_cfg(void) {
  // Enable overrun interrupt
  ADC1->CR1 |= (1U << ADC_CR1_OVRIE_Pos);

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
  ADC1->CR1 &= ~(1U << ADC_CR1_DISCEN_Pos);

  // Disable automated injected group conversion
  ADC1->CR1 &= ~(1U << ADC_CR1_JAUTO_Pos);

  // Enable scan mode for group conversions
  ADC1->CR1 |= (1U << ADC_CR1_SCAN_Pos);
}

static void adc_CR2_cfg(void) {
  // Enable continuous conversion
  ADC1->CR2 |= (1U << ADC_CR2_CONT_Pos);

  // Enable DMA (Direct Memory Access)
  ADC1->CR2 |= (1U << ADC_CR2_DMA_Pos);

  // Enable continuous DMA requests
  ADC1->CR2 |= (1U << ADC_CR2_DDS_Pos);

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

  // Start the regular channel conversion
  ADC1->CR2 |= (1U << ADC_CR2_SWSTART_Pos);
}

void adc_init(void) {
  /**
   * Enable the ADC 1 clock
   * Temperature sensor is only available on master ADC1 peripheral
   */
  RCC->APB2ENR |= (1U << RCC_APB2ENR_ADC1EN_Pos);

  adc_cfg();
  adc_CR1_cfg();
  adc_CR2_cfg();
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
