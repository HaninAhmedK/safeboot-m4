#include "common-defines.h"
#include <libopencm3/stm32/memorymap.h>
#include <libopencm3/cm3/vector.h>

#define BOOTLOADER_SIZE     (0X8000)
#define MAIN_APP_START_ADDR (FLASH_BASE + BOOTLOADER_SIZE)

void jump_to_main(void){
  typedef void (*void_fn) (void);
  
  vector_table_t* main_vector_table = (vector_table_t*)(MAIN_APP_START_ADDR);
  main_vector_table->reset();
}

int main(void){
  jump_to_main();

  // never return
  return 0;
}