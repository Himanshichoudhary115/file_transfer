#ifndef PACKET_H
#define PACKET_H

#define BUFFER_SIZE 1024

typedef struct {
    int seq;
    int size;
    char data[BUFFER_SIZE];
} Packet;

#endif
