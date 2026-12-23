#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/scb.h>

#include "core/system.h"

#define BOOTLOADER_SIZE (0x8000)

#define LED_PORT (GPIOA)
#define LED_PIN  (GPIO5)

static void vector_table_setup(void){
  /* Adding offset to where the main application looks for the Interrupt vector table */
  /* Because the bootloader sits at the start of the flash memory*/
  SCB_VTOR = BOOTLOADER_SIZE;
}

static void gpio_setup(void) {
  rcc_periph_clock_enable(RCC_GPIOA);
  gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN);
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
    
  }

  // Never return
  return 0;
}
