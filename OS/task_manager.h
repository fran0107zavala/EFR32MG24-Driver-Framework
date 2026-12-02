/**
 * @file    task_manager.h
 * @brief   Creation of the tasks defined in @ref TaskList.
 *
 * @ingroup OS_LAYER
 */
#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

/**
 * @addtogroup OS_LAYER
 * @{
 */

/**
 * @brief Creates every task in @ref TaskList.
 * @details Uses @c xTaskCreateStatic when @c EXAMPLE_USE_STATIC_ALLOCATION
 *          is 1 and @c xTaskCreate otherwise. A creation failure triggers
 *          @c configASSERT.
 *
 * @pre Must be called before starting the scheduler.
 */
void Task_Manager_Init(void);

/** @} */

#endif /* TASK_MANAGER_H */
