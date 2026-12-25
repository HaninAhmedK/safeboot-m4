#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/scb.h>

#include "core/system.h"
#include "core/uart.h"

#define BOOTLOADER_SIZE (0x8000)

#define LED_PORT (GPIOA)
#define LED_PIN  (GPIO5)

#define UART_PORT (GPIOA)
#define RX_PIN    (GPIO3)
#define TX_PIN    (GPIO2)

static void vector_table_setup(void){
  /* Adding offset to where the main application looks for the interrupt vector table */
  /* Because the bootloader sits at the start of the flash memory*/
  SCB_VTOR = BOOTLOADER_SIZE;
}

static void gpio_setup(void) {
  rcc_periph_clock_enable(RCC_GPIOA);
  gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN);

  // GPIO initialization for UART
  gpio_mode_setup(UART_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, TX_PIN | RX_PIN);
  gpio_set_af(UART_PORT, GPIO_AF7, TX_PIN | RX_PIN);
}

int main(void) {
  vector_table_setup();
  system_setup();
  gpio_setup();

  uint64_t start_time = system_get_ticks();

  while (1) {
    if(system_get_ticks() - start_time >= 1000){
      gpio_toggle(LED_PORT, LED_PIN);
      start_time = system_get_ticks();
    }

    uint8_t data = uart_read_byte();
    uart_write_byte(data + 1);
    
    // Do other work
  }

  // Never return
  return 0;
}
