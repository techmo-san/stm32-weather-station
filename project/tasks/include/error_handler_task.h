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

// Defining queue length for error IDs
#define QUEUE_LENGTH (10U)

// Define blink cycles for the LED in case of FreeRTOS event error
#define BLINK_CYCLES (10U)

/**
 * Enumeration to handle different types of errors from different FreeRTOS tasks
 */
typedef enum {
  EVT_OK = 0,              // No error event has occurred
  EVT_QUEUE_FULL,          // Event queue is full
  EVT_TEMP_RANGE_EXCEEDED, // CPU die temperature is beyond the defined range
  EVT_NUM                  // Total number of error events
} evt_id_e;

/**
 * Define event queue params
 */
evt_id_e evt_queue[QUEUE_LENGTH];
#define QUEUE_ITEM_SIZE (sizeof(evt_id_e))

// Define an array for error message drops (For e.g., if the queue is full)
uint8_t error_drop_cnt[QUEUE_LENGTH] = {0};

void ErrorHandler(void);     // Logic for the FreeRTOS task
void ErrorHandlerTask(void); // Create the FreeRTOS task

/**
 * Wrapper function to send an error message
 */
void ErrorHandlerTaskSendMsg(evt_id_e *evt);

#endif // !ERROR_HANDLER_TASK_H
