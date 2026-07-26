#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "client.h"
#include "../../shared/include/packet.h"

void packet_dispatch(
    Client *client,
    const Packet *packet);

#endif