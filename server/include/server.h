#ifndef SERVER_H
#define SERVER_H

#include "client_manager.h"


typedef struct Server
{
    int socket;

    ClientManager clients;

} Server;


int server_start(uint16_t port);


#endif