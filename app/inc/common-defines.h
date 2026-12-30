#ifndef INC_COMMON_DEFINES_H
#define INC_COMMON_DEFINES_H

#include <stdint.h>
#include <stdbool.h>

#define BOOTLOADER_SIZE (0x8000)

#define LED_PORT (GPIOA)
#define LED_PIN  (GPIO5)

#define UART_PORT (GPIOA)
#define RX_PIN    (GPIO3)
#define TX_PIN    (GPIO2)

#endif // INC_COMMON_DEFINES_H
