/**
 * @file error_handler_task.h
 *
 * FreeRTOS task for error handling
 *
 * @author techmo-san
 * @date 7th December 2026
 */

#ifndef ERROR_HANDLER_TASK_H
#define ERROR_HANDLER_TASK_H

#include "error.h"
#include <stdint.h>

// Define blink cycles for the LED in case of FreeRTOS event error
#define BLINK_CYCLES (10U)

/**
 * Enumeration to handle different types of errors from different FreeRTOS tasks
 */
typedef enum {
  EVT_OK = 0,              // No error event has occurred
  EVT_QUEUE_FULL,          // Event queue is full
  EVT_TEMP_RANGE_EXCEEDED, // CPU die temperature is beyond the defined range
  EVT_AWD,                 // Check if value exceeds the range specified inside the ADC_LTR and ADC_HTR registers
  EVT_NUM,                 // Total number of error events
} evt_id_e;

// Defining queue length for error IDs
#define QUEUE_LENGTH (10U)

// Define the length of event queue
#define QUEUE_ITEM_SIZE (sizeof(evt_id_e))

/**
 * Wrapper function to send an error message
 */
error_e ErrorHandlerSendMsg(evt_id_e evt_id);
void ErrorHandler(void);            // Create the FreeRTOS task
void ErrorHandlerTask(void *param); // Logic for the FreeRTOS task

#endif // !ERROR_HANDLER_TASK_H
