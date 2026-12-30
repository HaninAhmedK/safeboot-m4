#include "common-defines.h"
#include <libopencm3/stm32/memorymap.h>
#include <libopencm3/cm3/vector.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

#include "core/uart.h"
#include "core/system.h"
#include "comms.h"
#include "bl-flash.h"

#define MAIN_APP_START_ADDR (FLASH_BASE + BOOTLOADER_SIZE)

static void gpio_setup(void){
  rcc_periph_clock_enable(RCC_GPIOA);
  gpio_mode_setup(UART_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, RX_PIN | TX_PIN);
  gpio_set_af(UART_PORT, GPIO_AF7, TX_PIN | RX_PIN);
}

void jump_to_main(void){  
  vector_table_t* main_vector_table = (vector_table_t*)(MAIN_APP_START_ADDR);
  main_vector_table->reset();
}

int main(void){
  system_setup();
  // gpio_setup();
  // uart_setup();
  // comms_setup();

  uint8_t data[1024] = {0};
  for(uint16_t i = 0; i < 1024; i++){
    data[i] = i & 0xff;
  }

  bl_flash_erase_main_application();
  bl_flash_write(0x8008000, data, 1024);
  bl_flash_write(0x800C000, data, 1024);
  bl_flash_write(0x8010000, data, 1024);
  bl_flash_write(0x8020000, data, 1024);
  bl_flash_write(0x8040000, data, 1024);
  bl_flash_write(0x8060000, data, 1024);
  
  while(1){
    
  }
  // TODO: Teardown
  jump_to_main();

  // never return
  return 0;
}