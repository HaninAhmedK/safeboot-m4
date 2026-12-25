#include <libopencm3/stm32/rcc.h>
#include <libopencm3/cm3/nvic.h>
#include <libopencm3/stm32/f4/nvic.h>
#include <libopencm3/stm32/usart.h>

#include "core/uart.h"
#include "core/ring_buffer.h"

#define BAUD_RATE (115200)
#define RING_BUFFER_SIZE (64)

static ring_buffer_t rb = {0};
static uint8_t data_buffer[RING_BUFFER_SIZE] = {0};

void usart2_irq(void){
    const bool overrun_occurred = usart_get_flag(USART2, USART_FLAG_ORE) == 1;
    const bool received_data = usart_get_flag(USART2, USART_FLAG_RXNE) == 1;

    if(overrun_occurred || received_data){
        if(!ring_buffer_write(&rb, (uint8_t) usart_recv(USART2))){
            // handle failure 
        }
    }
}

void uart_setup(void){
    ring_buffer_setup(&rb, data_buffer, RING_BUFFER_SIZE);
    rcc_periph_clock_enable(RCC_USART2);

    usart_set_mode(USART2, USART_MODE_TX_RX);
    usart_set_flow_control(USART2, USART_FLOWCONTROL_NONE);
    usart_set_databits(USART2, 8);
    usart_set_baudrate(USART2, BAUD_RATE);
    usart_set_parity(USART2, 0);
    usart_set_stopbits(USART2, 1);

    usart_enable_rx_interrupt(USART2);
    nvic_enable_irq(NVIC_USART2_IRQ);

    usart_enable(USART2);
}

void uart_write(uint8_t* data, uint32_t len){
    for(uint32_t i = 0; i < len; i++){
        uart_write_byte(data[i]);
    }
}

void uart_write_byte(uint8_t data){
    usart_send_blocking(USART2, data);
}

uint32_t uart_read(uint8_t* data, uint32_t len){
    if(len == 0 ){
        return 0;
    }

    for(uint32_t i=0; i<len; i++){
        if(!ring_buffer_read(&rb, &data[i])){
            return i; // return no. of bytes read
        }
    }

    return len;
}

uint8_t uart_read_byte(void){
    uint8_t byte = 0;
    ring_buffer_read(&rb, &byte);
    return byte;
}

/* It is user's responsibilty to check if data is available before reading.
   They can use this function.
*/
bool uart_data_available(void){
    return !ring_buffer_empty(&rb);
}

