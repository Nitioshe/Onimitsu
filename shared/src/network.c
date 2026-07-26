#include "../include/network.h"

#include <sys/socket.h>

int send_all(int socket,
             const void *buffer,
             size_t length)
{
    const char *ptr = buffer;

    while (length > 0)
    {
        ssize_t sent =
            send(socket,
                 ptr,
                 length,
                 0);

        if (sent <= 0)
            return -1;

        ptr += sent;
        length -= sent;
    }

    return 0;
}

int recv_all(int socket,
             void *buffer,
             size_t length)
{
    char *ptr = buffer;

    while (length > 0)
    {
        ssize_t received =
            recv(socket,
                 ptr,
                 length,
                 0);

        if (received <= 0)
            return -1;

        ptr += received;
        length -= received;
    }

    return 0;
}

int send_packet(int socket,
                const Packet *packet)
{
    return send_all(socket,
                    packet,
                    sizeof(Packet));
}

int recv_packet(int socket,
                Packet *packet)
{
    if (recv_all(socket,
                 packet,
                 sizeof(Packet)) != 0)
    {
        return -1;
    }

    return packet_validate(packet) ? 0 : -1;
}