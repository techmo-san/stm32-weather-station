/**
 * @file main.c
 *
 * Application entry point
 *
 * @author techmo-san
 * @date 7th December, 2026
 */
#include <stdint.h>

#include "FreeRTOSTasks.h"
#include "adc.h"
#include "error_handler_task.h"
#include "flash.h"
#include "gpio.h"
#include "rcc.h"
#include "tim.h"

int main(void) {
  flash_wait_states_init(); // Initialise the flash wait states based on the MCU speed
  rcc_init();               // Reset and clock control: Change the CPU speed

  gpio_init(); // Initialise the GPIO drivers

  ErrorHandler();

  tim_2_init(); // Initialise the TIM2 driver
  adc_init();

  // Start the FreeRTOS Scheduler (Has the HIGHEST priority)
  vTaskStartScheduler();

  while (1)
    ; // Scheduler should never return here
}
