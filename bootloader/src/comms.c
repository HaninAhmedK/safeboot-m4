#include <assert.h>

#include "comms.h"
#include "core/uart.h"
#include "core/crc8.h"

static comms_state_t state = CommsState_Length;
static uint8_t data_byte_count = 0;

static comms_packet_t temp_packet = {0};
static comms_packet_t retx_packet = {0};
static comms_packet_t ack_packet = {0};
static comms_packet_t last_transmitted_packet = {0};

static comms_packet_t packet_buffer[PACKET_BUFFER_LENGTH];
static uint32_t packet_read_index = 0;
static uint32_t packet_write_index = 0;
static uint32_t packet_buffer_mask = PACKET_BUFFER_LENGTH - 1;

static void comms_packet_copy(const comms_packet_t* src, comms_packet_t* dest){
    dest->length = src->length;
    for(uint8_t i = 0; i < PACKET_DATA_LEN; i++){
        dest->data[i] = src->data[i];
    }
    dest->crc = src->crc;
}

static bool comms_is_ctrl_packet(comms_packet_t* packet, uint8_t byte){
    if(packet->length != 1){
        return false;
    }

    if(packet->data[0] != byte){
        return false;
    }

    return true;
}
void comms_setup(void){
    retx_packet.length = 1;
    retx_packet.data[0] = PACKET_RETX_DATA0;
    retx_packet.crc = comms_compute_crc(&retx_packet);

    ack_packet.length = 1;
    ack_packet.data[0] = PACKET_ACK_DATA0;
    ack_packet.crc = comms_compute_crc(&ack_packet);
}

bool comms_packets_available(void){
    return packet_read_index != packet_write_index;
}

void comms_update(void){
    while(uart_data_available()){
        switch(state){
            case CommsState_Length: {
                temp_packet.length = uart_read_byte();
                state = CommsState_Data;
            } break;

            case CommsState_Data: {
                temp_packet.data[data_byte_count++] = uart_read_byte();
                if(data_byte_count == PACKET_DATA_LEN){
                    data_byte_count = 0;
                    state = CommsState_Crc;
                }
            } break;

            case CommsState_Crc: {
                temp_packet.crc = uart_read_byte();
                /* for this, we are not using internal crc compute function because,
                   the unused bytes are already padded.*/
                uint8_t computed_crc = compute_crc8((uint8_t*)&temp_packet, PACKET_DATA_LEN + PACKET_LEN_BYTES);

                if(computed_crc != temp_packet.crc){
                    comms_write(&retx_packet);
                    state = CommsState_Length;
                    break;
                }

                if(comms_is_ctrl_packet(&temp_packet, PACKET_RETX_DATA0)){
                    // RETX Packet
                    comms_write(&last_transmitted_packet);
                    state = CommsState_Length;
                    break;
                }

                if(comms_is_ctrl_packet(&temp_packet, PACKET_ACK_DATA0)){
                    // ACK Packet
                    state = CommsState_Length;
                    break;
                }

                uint32_t next_write_index = (packet_write_index + 1) & packet_buffer_mask;
                assert(next_write_index != packet_read_index);

                comms_packet_copy(&temp_packet, &packet_buffer[packet_write_index]);
                packet_write_index = (packet_write_index + 1) & packet_buffer_mask;
                comms_write(&ack_packet);

                state = CommsState_Length;
            } break;

            default: {
                state = CommsState_Length;
                break;
            }

        }
    }
}

void comms_write(comms_packet_t* packet){
    uart_write((uint8_t*) packet, PACKET_LEN);
    comms_packet_copy(packet, &last_transmitted_packet);
}

void comms_read(comms_packet_t* packet){
    comms_packet_copy(&packet_buffer[packet_read_index], packet);
    packet_read_index = (packet_read_index + 1) & packet_buffer_mask;
}

/* This function also pads the leftover bytes in data section */
uint8_t comms_compute_crc(comms_packet_t* packet){
    for(uint8_t i = packet->length; i < PACKET_DATA_LEN; i++){
        packet->data[i] = 0xFF;
    }

    uint8_t crc = compute_crc8((uint8_t*)packet, PACKET_DATA_LEN + PACKET_LEN_BYTES);
    return crc;
}

