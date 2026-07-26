#ifndef HANDLERS_H
#define HANDLERS_H

#include "client.h"

#include "../../shared/include/packet.h"


void handle_login(
    Client *client,
    const Packet *packet);


void handle_message(
    Client *client,
    const Packet *packet);


void handle_private(
    Client *client,
    const Packet *packet);


void handle_ping(
    Client *client,
    const Packet *packet);


void handle_disconnect(
    Client *client,
    const Packet *packet);


void handle_unknown(
    Client *client,
    const Packet *packet);


#endif