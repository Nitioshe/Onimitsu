#ifndef PACKET_H
#define PACKET_H

#include "config.h"
#include "protocol.h"

#include <stdint.h>

typedef struct
{
    uint16_t version;
    uint16_t type;
    uint32_t flags;
    uint64_t packet_id;

    char sender[MAX_USERNAME_LENGTH];
    char receiver[MAX_USERNAME_LENGTH];

    uint32_t payload_size;
    char payload[MAX_PAYLOAD_LENGTH];

} Packet;

/* Validateur */

int packet_validate(const Packet *packet);

/* Initialisation */

void packet_init(Packet *packet);

/* Génération */

uint64_t packet_generate_id(void);

/* Constructeurs */

void packet_make_login(
    Packet *packet,
    const char *username);

void packet_make_message(
    Packet *packet,
    const char *sender,
    const char *message);

void packet_make_private(
    Packet *packet,
    const char *sender,
    const char *receiver,
    const char *message);

void packet_make_server(
    Packet *packet,
    const char *message);

void packet_make_disconnect(
    Packet *packet,
    const char *username);

/* Utilitaires */

void packet_set_sender(
    Packet *packet,
    const char *sender);

void packet_set_receiver(
    Packet *packet,
    const char *receiver);

void packet_set_payload(
    Packet *packet,
    const char *payload);

#endif