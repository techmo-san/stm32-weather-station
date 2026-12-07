/**
 * @file error_handler_task.c
 *
 * FreeRTOS task for error handling
 *
 * @author techmo-san
 * @date 7th December 2026
 */

#include "error_handler_task.h"
#include "FreeRTOSTasks.h"
#include "error.h"
#include "led.h"

// Create the error queue
QueueHandle_t xErrorQueue = NULL;

/**
 * @brief Blink user LED in case of an error event
 * @param None
 * @return None
 */
static void ErrorLEDBlink(void) {
  // Blink the user LED for defined cycles
  for (uint8_t i = 0; i < BLINK_CYCLES; i++) {
    led_on();
    vTaskDelay(500);
    led_off();
  }

  // User LED is persistent ON
  led_on();
}

error_e ErrorHandlerSendMsg(evt_id_e *evt_id) {
  if ((*evt_id >= EVT_NUM)) {
    return ERR_FAIL_FREERTOS;
  }

  /**
   * Send event error ID to the back of the queue and 
   * wait for 10 ms for queue space to become available
   */
  if (xQueueSendToBack(xErrorQueue, evt_id, pdMS_TO_TICKS(10)) != pdPASS) {
    error_drop_cnt[*evt_id]++;
    return ERR_FAIL_FREERTOS;
  }

  return ERR_OK;
}

void ErrorHandler(void *param) {
  xErrorQueue = xQueueCreate(QUEUE_LENGTH, QUEUE_ITEM_SIZE);

  // Confirm queue creation
  if (xErrorQueue == NULL) {
    led_on(); // Switch on user LED
    while (1) // Halt here indefinitely
      ;
  }

  // To-Do
  // - Receiving error ID and then blink LED
  while (1) {
    switch
  }

  vTaskDelete(NULL); // Delete the task that called this function
}

// Start the FreeRTOS task
void ErrorHandlerTask(void) {
  configASSERT(pdPASS ==
               xTaskCreate(ErrorHandler, "Error Handler Task", ERROR_HANDLER_TASK_STACK_SIZE, NULL, ERROR_HANDLER_TASK_STACK_PRIORITY, NULL));
}

void ErrorHandlerTaskSendMsg(evt_id_e *evt) {}
