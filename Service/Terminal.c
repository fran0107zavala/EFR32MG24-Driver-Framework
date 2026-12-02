/**
 * @file    Terminal.c
 * @brief   UART command interpreter.
 * @details Contains the command table, line parsing (@c process_line) and the character input state machine (@ref Terminal_Poll). To add a command: write its @c cmd_xxx function and add a row to @c cmd_table.
 *
 * @ingroup SERVICE_TERMINAL
 */
#include "Terminal.h"
#include "Pwm_cfg.h"
#include "Uart_cfg.h"
#include "Led_Driver.h"
#include "task_app.h"
#include <string.h>
#include "PWM_Driver.h"
#include "stdlib.h"
#include "NvData.h"
#include "../Memory/Eeprom_Int.h"
#include <stdio.h>
#include "I2C_ctrl.h"
#include "ADXL345.h"

/** @brief Maximum command line length, including the terminator. */
#define CMD_BUF_SIZE 64U
/** @brief Number of commands in @c cmd_table. */
#define CMD_COUNT (sizeof(cmd_table) / sizeof(cmd_table[0]))


/**
 * @brief Command handler prototype.
 * @param[in] arg First argument typed after the command, or @c NULL if none.
 */
typedef void (*cmd_fn_t)(const char *arg);

/** @brief Command table entry. */
typedef struct {
    const char *name;
    cmd_fn_t    fn;
    const char *help;
} cmd_t;

/** @copydoc accel_monitor */
bool accel_monitor = false;
/** @copydoc terminal_typing */
volatile bool terminal_typing = false;

static void cmd_help(const char *arg);
static void cmd_led_on(const char *arg);
static void cmd_led_off(const char *arg);
static void cmd_pwm(const char *arg);
static void cmd_save(const char *arg);
static void cmd_info(const char *arg);
static void cmd_accel_on(const char *arg);
static void cmd_accel_off(const char *arg);
static void cmd_clear(const char *arg);

/** @brief Available commands (name, handler and help text). */
static const cmd_t cmd_table[] =
{
    { "help",       cmd_help,       "help                   lista los comandos" },
    { "led_on",     cmd_led_on,     "led_on                 enciende el LED" },
    { "led_off",    cmd_led_off,    "led_off                apaga el LED" },
    { "pwm",        cmd_pwm,        "pwm <0-100>            ajusta duty" },
    { "save",       cmd_save,       "save                   guarda configuracion" },
    { "info",       cmd_info,       "info                   muestra configuracion" },
    { "accel_on",   cmd_accel_on,   "accel_on               muestra inclinacion en 3 ejes"},
    { "accel_off",  cmd_accel_off,  "accel_off              apaga la inclinacion"},
    { "clear",      cmd_clear,      "clear                  limpia la terminal"}
};

/** @copydoc Terminal_Init */
void Terminal_Init(void)
{
    uart_init(&uart1_cfg);
}

/** @copydoc Send_Msg */
void Send_Msg(const char *Message)
{
    uart_send_string(&uart1_cfg, Message);
}

/** @brief @c help command: lists the available commands. @param[in] arg Unused. */
static void cmd_help(const char *arg)
{
    (void)arg;
    Send_Msg("\r\nLista de comandos:\r\n");

    for (size_t i = 1; i < CMD_COUNT; i++) {
        Send_Msg(cmd_table[i].help);
        Send_Msg("\r\n");
    }
    Send_Msg("\r\n");
}

/** @brief @c led_on command: turns the LED on and disables automatic blinking. @param[in] arg Unused. */
static void cmd_led_on(const char *arg)
{
    (void)arg;
    g_blink_enabled = false;  
    g_nv_data.led_state = 1;
    Led_on();
    Send_Msg("Led encendido\r\n\n");
}

/** @brief @c led_off command: turns the LED off and disables automatic blinking. @param[in] arg Unused. */
static void cmd_led_off(const char *arg)
{
    (void)arg;
    g_blink_enabled = false;
    g_nv_data.led_state = 0;
    Led_off();
    Send_Msg("Led apagado\r\n\n");
}

/**
 * @brief @c pwm @c <0-100> command: sets the duty cycle.
 * @param[in] arg Duty cycle in percent, as text. Above 100 the reply is "Duty invalido".
 *
 * @note If @p arg is @c NULL, @c atoi would dereference a null pointer; it should be validated.
 */
static void cmd_pwm(const char *arg)
{
    uint32_t duty = atoi(arg);

    if (duty > 100)
    {
        Send_Msg("Duty invalido\r\n");
        return;
    }

    g_nv_data.pwm_duty = duty;

    pwm_set_duty(&pwm_pin, duty);

    Send_Msg("PWM actualizado\r\n\n");
}

/** @brief @c save command: stores @ref g_nv_data in non-volatile memory. @param[in] arg Unused. */
static void cmd_save(const char *arg)
{
    (void)arg;

    if (eeprom_write(NVDATA_KEY,
                     &g_nv_data,
                     sizeof(g_nv_data)) == EEPROM_OK)
    {
        Send_Msg("Datos guardados\r\n\n");
    }
    else
    {
        Send_Msg("Error al guardar\r\n\n");
    }
}

/** @brief @c info command: shows boot counter, PWM duty and LED state. @param[in] arg Unused. */
static void cmd_info(const char *arg)
{
    (void)arg;

    char msg[128];

    snprintf(msg,
             sizeof(msg),
             "Boots=%lu PWM=%u LED=%u\r\n\n",
             (unsigned long)g_nv_data.boot_counter,
             g_nv_data.pwm_duty,
             g_nv_data.led_state);

    Send_Msg(msg);
}

/** @brief @c accel_on command: enables the continuous ADXL345 monitor. @param[in] arg Unused. */
static void cmd_accel_on(const char *arg)
{
    (void)arg;

    accel_monitor = true;

    Send_Msg("\r\nMonitor ADXL345 ON\r\n ");
    Send_Msg("\r\n");
}

/** @brief @c accel_off command: disables the ADXL345 monitor. @param[in] arg Unused. */
static void cmd_accel_off(const char *arg)
{
    (void)arg;

    accel_monitor = false;

    Send_Msg("\r");
    Send_Msg("\r\nMonitor ADXL345 OFF\r\n");
    Send_Msg("\r\n");
}

/** @brief @c clear command: clears the screen using ANSI sequences. @param[in] arg Unused. */
static void cmd_clear(const char *arg)
{
    (void)arg;

    /* Clear screen and move cursor to 0,0 */
    Send_Msg("\033[2J");
    Send_Msg("\033[H");
}

/**
 * @brief Splits the line into command and argument and runs the handler.
 * @details Looks the first token up in @c cmd_table; if not found, replies "comando desconocido".
 *
 * @param[in,out] line @c '\0'-terminated line. It is modified (strtok).
 */
static void process_line(char *line)
{
    char *cmd;
    char *arg;

    cmd = strtok(line, " ");
    arg = strtok(NULL, " ");

    if (cmd == NULL)
    {
        return;
    }

    for (size_t i = 0; i < CMD_COUNT; i++)
    {
        if (strcmp(cmd, cmd_table[i].name) == 0)
        {
            cmd_table[i].fn(arg);
            return;
        }
    }

    Send_Msg("comando desconocido\r\n\n");
}


/** @copydoc Terminal_Poll */
void Terminal_Poll(void)
{
    static char line[CMD_BUF_SIZE];
    static uint32_t len = 0;

    while (uart_available(&uart1_cfg))
    {
        char c = (char)uart_read_byte(&uart1_cfg);

        if (c == '\r' || c == '\n')
        {
            if (accel_monitor)
            {
                accel_monitor = false;

                /* leave the accelerometer line */
                Send_Msg("\r\n>> ");
                len = 0;
                return;
            }

            if (len > 0)
            {
                line[len] = '\0';
                len = 0;

                process_line(line);

                Send_Msg("\r\n>> ");
            }
        }
        else if (c == '\b' || c == 0x7F)
        {
            if (len > 0)
            {
                len--;
                Send_Msg("\b \b");
            }
        }
        else if (c >= 32 && c < 127 && len < CMD_BUF_SIZE - 1U)
        {
            line[len++] = c;
            uart_send_byte(&uart1_cfg, (uint8_t)c);
        }
    }
}