#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>


typedef enum
{
    PKT_NONE = 0,

    PKT_LOGIN,
    PKT_LOGIN_OK,
    PKT_LOGIN_ERROR,

    PKT_MESSAGE,
    PKT_PRIVATE_MESSAGE,

    PKT_JOIN_ROOM,
    PKT_LEAVE_ROOM,

    PKT_USER_LIST,

    PKT_PING,
    PKT_PONG,

    PKT_DISCONNECT,

    PKT_SERVER_MESSAGE,

    PKT_ERROR

} PacketType;


/*
 * Fonctions protocole
 */

const char *protocol_type_name(uint16_t type);

int protocol_type_valid(uint16_t type);


#endif