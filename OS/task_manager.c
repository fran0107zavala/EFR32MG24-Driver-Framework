/**
 * @file    task_manager.c
 * @brief   Task creation from the configuration table.
 *
 * @ingroup OS_LAYER
 */
#include "task_manager.h"
#include "task_cfg.h"

/** @copydoc Task_Manager_Init */
void Task_Manager_Init(void)
{
    uint32_t i;

    for(i = 0; i < TaskCount; i++)
    {
#if (EXAMPLE_USE_STATIC_ALLOCATION == 1)

        TaskHandle_t xHandle;

        xHandle = xTaskCreateStatic(
                        TaskList[i].task_func,
                        TaskList[i].name,
                        TaskList[i].stack_size,
                        NULL,
                        TaskList[i].priority,
                        TaskList[i].stack,
                        TaskList[i].tcb);

        configASSERT(xHandle != NULL);

#else

        BaseType_t xReturned;

        xReturned = xTaskCreate(
                        TaskList[i].task_func,
                        TaskList[i].name,
                        TaskList[i].stack_size,
                        NULL,
                        TaskList[i].priority,
                        NULL);

        configASSERT(xReturned == pdPASS);

#endif
    }
}