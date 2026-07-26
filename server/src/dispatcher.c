#include "../include/dispatcher.h"
#include "../include/handlers.h"

void packet_dispatch(
    Client *client,
    const Packet *packet)
{
    switch(packet->type)
    {
        case PKT_LOGIN:

            handle_login(client, packet);

            break;

        case PKT_MESSAGE:

            handle_message(client, packet);

            break;

        case PKT_PRIVATE_MESSAGE:

            handle_private(client, packet);

            break;

        case PKT_PING:

            handle_ping(client, packet);

            break;

        case PKT_DISCONNECT:

            handle_disconnect(client, packet);

            break;

        default:

            handle_unknown(client, packet);

            break;
    }
}