/**
 * @file gpio.h
 *
 * Application entry point
 *
 * @author techmo-san
 * @date 7th December, 2026
 */
#include <stdint.h>

#include "FreeRTOSConfig.h"
#include "FreeRTOSTasks.h"
#include "error_handler_task.h"
#include "flash.h"
#include "gpio.h"
#include "mcu.h"
#include "rcc.h"

// REMOVE
#include "led.h"

int main(void) {
  flash_wait_states_init(); // Initialise the flash wait states based on the MCU speed
  rcc_init();               // Reset and clock control: Change the CPU speed

  gpio_init(); // Initialise the GPIO drivers

  led_on();
  led_off();

  ErrorHandler();
  ErrorHandlerSendMsg(EVT_QUEUE_FULL);

  // Start the FreeRTOS Scheduler (Has the HIGHEST priority)
  vTaskStartScheduler();

  while (1)
    ; // Scheduler should never return here
}
