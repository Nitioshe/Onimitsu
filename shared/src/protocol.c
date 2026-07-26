#include "../include/protocol.h"


const char *protocol_type_name(uint16_t type)
{
    switch(type)
    {
        case PKT_NONE:
            return "NONE";

        case PKT_LOGIN:
            return "LOGIN";

        case PKT_LOGIN_OK:
            return "LOGIN_OK";

        case PKT_LOGIN_ERROR:
            return "LOGIN_ERROR";

        case PKT_MESSAGE:
            return "MESSAGE";

        case PKT_PRIVATE_MESSAGE:
            return "PRIVATE_MESSAGE";

        case PKT_JOIN_ROOM:
            return "JOIN_ROOM";

        case PKT_LEAVE_ROOM:
            return "LEAVE_ROOM";

        case PKT_USER_LIST:
            return "USER_LIST";

        case PKT_PING:
            return "PING";

        case PKT_PONG:
            return "PONG";

        case PKT_DISCONNECT:
            return "DISCONNECT";

        case PKT_SERVER_MESSAGE:
            return "SERVER_MESSAGE";

        case PKT_ERROR:
            return "ERROR";

        default:
            return "UNKNOWN";
    }
}


int protocol_type_valid(uint16_t type)
{
    if (type <= PKT_NONE)
        return 0;


    if (type > PKT_ERROR)
        return 0;


    return 1;
}