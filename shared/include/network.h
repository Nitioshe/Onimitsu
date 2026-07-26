#ifndef NETWORK_H
#define NETWORK_H

#include "packet.h"

#include <stddef.h>

int send_all(int socket,
             const void *buffer,
             size_t length);

int recv_all(int socket,
             void *buffer,
             size_t length);

int send_packet(int socket,
                const Packet *packet);

int recv_packet(int socket,
                Packet *packet);

#endif