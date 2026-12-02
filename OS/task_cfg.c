/**
 * @file    task_cfg.c
 * @brief   Task table and associated static memory.
 * @details Each task has its own static stack and TCB. The commented-out tasks (@c blink_task, @c pwm_task) are disabled; only the terminal task is created.
 *
 * @ingroup OS_LAYER
 */
#include "task_cfg.h"
#include "task_app.h"

static StaticTask_t blink_tcb;
static StackType_t blink_stack[BLINK_TASK_STACK_SIZE];

static StaticTask_t pwm_tcb;
static StackType_t pwm_stack[PWM_TASK_STACK_SIZE];

static StaticTask_t uart_tcb;
static StackType_t uart_stack[UART_TASK_STACK_SIZE];

/** @copydoc TaskList */
const task_cfg_t TaskList[] =
{
    {
        .task_func  = Terminal_task,
        .name       = "CMD",
        .stack_size = UART_TASK_STACK_SIZE,
        .priority   = UART_TASK_PRIO,
        .stack      = uart_stack,
        .tcb        = &uart_tcb
    }
};

/** @copydoc TaskCount */
const uint32_t TaskCount =
    sizeof(TaskList) / sizeof(TaskList[0]);