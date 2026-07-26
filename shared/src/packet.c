#include "../include/packet.h"
#include "../include/protocol.h"

#include <string.h>
#include <stdatomic.h>

static atomic_uint_fast64_t next_packet_id = 1;

uint64_t packet_generate_id(void)
{
    return atomic_fetch_add(&next_packet_id, 1);
}

int packet_validate(const Packet *packet)
{
    if (packet == NULL)
        return 0;


    if (packet->version != PROTOCOL_VERSION)
        return 0;


    if (!protocol_type_valid(packet->type))
        return 0;


    if (packet->payload_size > MAX_PAYLOAD_LENGTH)
        return 0;


    return 1;
}

void packet_init(Packet *packet)
{
    if(packet == NULL)
        return;


    memset(packet, 0, sizeof(Packet));


    packet->version = PROTOCOL_VERSION;

    packet->packet_id = packet_generate_id();
}

void packet_set_sender(Packet *packet,
                       const char *sender)
{
    if(packet == NULL || sender == NULL)
        return;


    strncpy(packet->sender,
            sender,
            MAX_USERNAME_LENGTH - 1);


    packet->sender[MAX_USERNAME_LENGTH - 1] = '\0';
}

void packet_set_receiver(Packet *packet,
                         const char *receiver)
{
    if(packet == NULL || receiver == NULL)
        return;


    strncpy(packet->receiver,
            receiver,
            MAX_USERNAME_LENGTH - 1);


    packet->receiver[MAX_USERNAME_LENGTH - 1] = '\0';
}

void packet_set_payload(Packet *packet,
                        const char *payload)
{
    if(packet == NULL || payload == NULL)
        return;


    strncpy(packet->payload,
            payload,
            MAX_PAYLOAD_LENGTH - 1);


    packet->payload[MAX_PAYLOAD_LENGTH - 1] = '\0';


    packet->payload_size =
        (uint32_t)strlen(packet->payload);
}

void packet_make_login(Packet *packet,
                       const char *username)
{
    packet_init(packet);

    packet->type = PKT_LOGIN;

    packet_set_sender(packet,
                      username);
}

void packet_make_message(Packet *packet,
                         const char *sender,
                         const char *message)
{
    packet_init(packet);

    packet->type = PKT_MESSAGE;

    packet_set_sender(packet,
                      sender);

    packet_set_payload(packet,
                       message);
}

void packet_make_private(Packet *packet,
                         const char *sender,
                         const char *receiver,
                         const char *message)
{
    packet_init(packet);

    packet->type = PKT_PRIVATE_MESSAGE;

    packet_set_sender(packet,
                      sender);

    packet_set_receiver(packet,
                        receiver);

    packet_set_payload(packet,
                       message);
}

void packet_make_server(Packet *packet,
                        const char *message)
{
    packet_init(packet);

    packet->type = PKT_SERVER_MESSAGE;

    packet_set_sender(packet,
                      "SERVER");

    packet_set_payload(packet,
                       message);
}

void packet_make_disconnect(Packet *packet,
                            const char *username)
{
    packet_init(packet);

    packet->type = PKT_DISCONNECT;

    packet_set_sender(packet,
                      username);
}