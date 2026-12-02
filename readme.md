# EFR32MG24 Driver Framework

Layered driver framework for the **Silicon Labs EFR32MG24** microcontroller, running on **FreeRTOS**. It separates hardware access, device drivers, services and the application, so each layer only depends on the one below it.

The example application is a **UART command terminal** that controls an LED, a PWM output and an ADXL345 accelerometer, and stores its settings in non-volatile memory.

The layer structure is inspired by AUTOSAR Classic (MCAL, ECU Abstraction, Services, Application). It is not an AUTOSAR-compliant implementation: there is no RTE, and the APIs do not follow the AUTOSAR BSW specifications.

## Architecture

```
┌──────────────────────────────────────────────┐
│ App        task_app        FreeRTOS tasks    │
├──────────────────────────────────────────────┤
│ OS         task_cfg / task_manager           │
├──────────────────────────────────────────────┤
│ Service    Terminal, NvData                  │
├──────────────────────────────────────────────┤
│ ECU        ADXL345, Led_Driver, PWM_Driver   │
│ Memory     Eeprom_Int (NVM3)                 │
├──────────────────────────────────────────────┤
│ MCAL       GPIO, I2C, PWM, UART              │
├──────────────────────────────────────────────┤
│ Silicon Labs SDK (sl_gpio, emlib, NVM3)      │
└──────────────────────────────────────────────┘
```

Each MCAL peripheral is split into two files:

| File          | Contents                                                          |
|---------------|-------------------------------------------------------------------|
| `*_cfg.h/.c`  | Configuration struct and its instances (pins, hardware instance, frequency). |
| `*_ctrl.h/.c` | Functions that operate on a configuration (`init`, `read`, `write`...). |

To port to another board or change pins, only the `*_cfg.c` file needs to be edited; the control code stays the same.

## Repository layout

```
App/              Application tasks
ECU_Abstraction/  Device drivers: ADXL345, LED, PWM
MCAL/             GPIO, I2C, PWM, Uart (each with _cfg and _ctrl)
Memory/           Non-volatile storage on top of NVM3
OS/               Task table and FreeRTOS task creation
Service/          Command terminal and persistent data
Doxyfile          Documentation generator configuration
```

## Hardware

| Function          | Peripheral        | Pins                  |
|-------------------|-------------------|-----------------------|
| User LED          | GPIO              | PA4                   |
| UART (115200 8N1) | EUSART0           | TX = PA5, RX = PA6    |
| I2C (100 kHz)     | I2C0              | SCL = PB4, SDA = PB5  |
| PWM (1 kHz)       | TIMER0 channel 0  | PA0                   |
| Accelerometer     | ADXL345 over I2C  | address `0x53`        |

Target MCU: `EFR32MG24B210F1536IM48`.

## Terminal commands

Open a serial terminal at 115200 baud and type:

| Command       | Action                                              |
|---------------|-----------------------------------------------------|
| `help`        | Lists the commands                                  |
| `led_on`      | Turns the LED on                                    |
| `led_off`     | Turns the LED off                                   |
| `pwm <0-100>` | Sets the PWM duty cycle                             |
| `save`        | Saves the settings to non-volatile memory           |
| `info`        | Shows boot counter, PWM duty and LED state          |
| `accel_on`    | Streams X/Y/Z acceleration (press Enter to stop)    |
| `accel_off`   | Stops the accelerometer monitor                     |
| `clear`       | Clears the screen                                   |

To add a command: write a `cmd_xxx` function in `Service/Terminal.c` and add a row to `cmd_table`.

> Note: the messages printed by the terminal are still in Spanish.

## Building

The project is built inside **Simplicity Studio 5** (Silicon Labs SDK + FreeRTOS + NVM3). `CMakeLists.txt` adds the framework sources and expects the `blink_kernel_freertos` SLC project that provides the SDK. If the framework lives elsewhere, set:

```
cmake -DFRAMEWORK_DIR=<path/to/framework> ...
```

## Documentation

All code is commented in Doxygen format. To generate the HTML:

```
doxygen Doxyfile
```

Output is written to `docs/html/index.html`. Requires [Doxygen](https://www.doxygen.nl/) and, optionally, Graphviz for dependency graphs.

## Known limitations

- PWM pin routing is fixed to TIMER0 channel 0.
- I2C routing is fixed to `I2C0` and UART routing to `EUSART0`.
- UART reception is polled; the interrupt-driven circular buffer is implemented but disabled.
- The ADXL345 is read as raw counts, with no conversion to *g*.
