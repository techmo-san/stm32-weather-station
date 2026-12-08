#ifndef FREERTOSTASKS_H_
#define FREERTOSTASKS_H_

/**
 * Include FreeRTOS files
 */
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

/**
 * User defined config variables to define the startup task.
 * This task is supposd to have the highest priority compared to the other tasks that will be created.
 * Although this will be deleted later.
 */
#define STARTUP_TASK_STACK_SIZE (512)

/**
 * Define Error Handling Task properties
 */
#define ERROR_HANDLER_TASK_STACK_SIZE (256)
#define ERROR_HANDLER_TASK_STACK_PRIORITY (configMAX_PRIORITIES - 1) // Highest priority that can be given to a FreeRTOS task

#endif // !FREERTOSTASKS_H_
