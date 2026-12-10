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

// Define an array for error message drops (For e.g., if the queue is full)
static uint8_t error_drop_cnt[EVT_NUM] = {0};

/**
 * @brief Blink user LED in case of an error event
 * @param None
 * @return None
 */
static void ErrorLEDBlink(void) {
  // Blink the user LED for defined cycles
  for (uint8_t i = 0; i < BLINK_CYCLES; i++) {
    led_on();
    vTaskDelay(pdMS_TO_TICKS(500));
    led_off();
    vTaskDelay(pdMS_TO_TICKS(500));
  }

  // User LED is persistent ON
  led_on();
}

error_e ErrorHandlerSendMsg(evt_id_e evt_id) {
  if (evt_id >= EVT_NUM) {
    return ERR_FAIL_FREERTOS;
  }

  /**
   * Send event error ID to the back of the queue and
   * wait for 10 ms for queue space to become available
   */
  if (xQueueSendToBack(xErrorQueue, &evt_id, pdMS_TO_TICKS(10)) != pdPASS) {
    error_drop_cnt[evt_id]++;
    return ERR_FAIL_FREERTOS;
  }

  return ERR_OK;
}

void ErrorHandler(void) {
  xErrorQueue = xQueueCreate(QUEUE_LENGTH, QUEUE_ITEM_SIZE);

  // Confirm queue creation
  if (xErrorQueue == NULL) {
    led_on(); // Switch on user LED
    while (1) // Halt here indefinitely
      ;
  }

  // Create the error handler task
  configASSERT(
      pdPASS ==
      xTaskCreate(
          ErrorHandlerTask, "Error Handler Task", ERROR_HANDLER_TASK_STACK_SIZE, (void *) xErrorQueue, ERROR_HANDLER_TASK_STACK_PRIORITY, NULL));
}

void ErrorHandlerTask(void *param) {
  QueueHandle_t xQueue = (QueueHandle_t) param;
  evt_id_e received_id;

  while (1) {
    if (xQueueReceive(xQueue, &received_id, portMAX_DELAY) == pdPASS) {
      switch (received_id) {
      case EVT_OK:
        break; // All good!
      case EVT_QUEUE_FULL:
      case EVT_TEMP_RANGE_EXCEEDED:
      case EVT_AWD:
      default:
        ErrorLEDBlink();
        break;
      }
    }
  }
}
