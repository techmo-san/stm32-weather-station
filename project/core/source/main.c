/**
 * Application entry point
 * Pure CMSIS + FreeRTOS
 */
#include <stdint.h>

#include "FreeRTOSConfig.h"
#include "FreeRTOSTasks.h"
#include "flash.h"
#include "mcu.h"
#include "rcc.h"

static void vStartup(void);

int main(void) {
  // Start the task
  vStartup();

  flash_wait_states_cfg();
  rcc_init();

  // Start the FreeRTOS Scheduler (Has the HIGHEST priority)
  vTaskStartScheduler();
}

/**
 * Creates the startup task used for FreeRTOS initialisations on startup
 */
static void vStartupTask(void *param) {
  (void)param;

  // vErrorHandlerSendMsg(EVT_SYSTEM_HEALTH_TEMP_EXCEEDED);

  // Delete startup task after creating other tasks
  vTaskDelete(NULL);
}

/**
 * Create startup task
 */
static void vStartup(void) {
  configASSERT(pdPASS == xTaskCreate(vStartupTask, "Startup Task", STARTUP_TASK_STACK_SIZE, NULL, STARTUP_TASK_PRIORITY, NULL));
}
