#include "common-defines.h"
#include <libopencm3/stm32/memorymap.h>

#define BOOTLOADER_SIZE     (0X8000)
#define MAIN_APP_START_ADDR (FLASH_BASE + BOOTLOADER_SIZE)

void jump_to_main(void){
  typedef void (*void_fn) (void);
  
  uint32_t* reset_vector_entry = (uint32_t*)(MAIN_APP_START_ADDR + 4U);
  uint32_t* reset_vector = (uint32_t*)(*reset_vector_entry);
  void_fn jump_to = (void_fn) reset_vector;

  jump_to();
}

int main(void){
  jump_to_main();

  // never return
  return 0;
}