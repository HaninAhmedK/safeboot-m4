#ifndef COMMS_H
#define COMMS_H

#include "common-defines.h"

#define PACKET_DATA_LEN   (16)
#define PACKET_LEN_BYTES  (1)
#define PACKET_CRC_BYTES  (1)
#define PACKET_LEN        (PACKET_LEN_BYTES + PACKET_CRC_BYTES + PACKET_DATA_LEN)

#define PACKET_RETX_DATA0 (0x19)
#define PACKET_ACK_DATA0  (0x15)

#define PACKET_BUFFER_LENGTH (8)

typedef struct comms_packet_t {
    uint8_t length;
    uint8_t data[PACKET_DATA_LEN];
    uint8_t crc;
} comms_packet_t;

typedef enum comms_state_t {
    CommsState_Length,
    CommsState_Data,
    CommsState_Crc,
} comms_state_t;

void comms_setup(void);
bool comms_packets_available(void);
void comms_update(void);
void comms_write(comms_packet_t* packet);
void comms_read(comms_packet_t* packet);
uint8_t comms_compute_crc(comms_packet_t* packet);

#endif