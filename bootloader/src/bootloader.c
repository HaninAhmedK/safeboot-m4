#include "common-defines.h"
#include <libopencm3/stm32/memorymap.h>
#include <libopencm3/cm3/vector.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/stm32/rcc.h>

#include "core/uart.h"
#include "core/system.h"
#include "comms.h"

#define BOOTLOADER_SIZE     (0X8000)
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
  gpio_setup();
  uart_setup();
  comms_setup();

  comms_packet_t packet = {
    .length = 1,
    .data = {1,2,3,4,5,6,7,8,9, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff},
    .crc = 0
  };

  packet.crc = comms_compute_crc(&packet);

  while(1){
    comms_write(&packet);
    
    system_delay(500);
  }
  // TODO: Teardown
  jump_to_main();

  // never return
  return 0;
}