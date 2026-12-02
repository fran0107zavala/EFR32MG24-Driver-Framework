/**
 * @file    task_cfg.h
 * @brief   Types and table for FreeRTOS task configuration.
 * @details Each task is described by a @ref task_cfg_t and registered in
 *          @c TaskList (defined in @c task_cfg.c). @ref Task_Manager_Init
 *          walks the table and creates the tasks, so adding a task only
 *          requires adding one entry.
 *
 * @ingroup OS_LAYER
 */
#ifndef TASK_CFG_H
#define TASK_CFG_H

#include "FreeRTOS.h"
#include "task.h"
#include <stdint.h>

/**
 * @defgroup OS_LAYER OS
 * @brief    FreeRTOS task configuration and startup.
 * @{
 */

/** @brief FreeRTOS task descriptor. */
typedef struct
{
    TaskFunction_t task_func;   /**< Task entry function. */
    const char    *name;        /**< Task name (for debugging). */
    uint32_t       stack_size;  /**< Stack size in words. */
    UBaseType_t    priority;    /**< FreeRTOS priority. */

    StackType_t   *stack;       /**< Static stack (static allocation only). */
    StaticTask_t  *tcb;         /**< Static TCB (static allocation only). */
} task_cfg_t;

/** @brief Table of tasks to create at startup. */
extern const task_cfg_t TaskList[];

/** @brief Number of entries in @ref TaskList. */
extern const uint32_t TaskCount;

/** @} */

#endif /* TASK_CFG_H */
