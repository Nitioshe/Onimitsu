#include "../include/handlers.h"
#include "../include/server.h"
#include "../include/client_manager.h"

#include "../../shared/include/network.h"

#include <stdio.h>
#include <string.h>

void handle_login(
    Client *client,
    const Packet *packet)
{
    strncpy(client->username,
            packet->sender,
            USERNAME_LENGTH - 1);


    client->username[USERNAME_LENGTH - 1] = '\0';


    client->authenticated = 1;


    printf("[LOGIN] %s\n",
           client->username);



    if(client->server == NULL)
    {
        printf("[ERROR] Client has no server reference\n");
        return;
    }


    client_manager_add(
        &client->server->clients,
        client);



    Packet notification;


    packet_make_server(
        &notification,
        "A new user joined Onimitsu");


    client_manager_broadcast(
        &client->server->clients,
        &notification);
}

void handle_message(
    Client *client,
    const Packet *packet)
{
    if(client->server == NULL)
        return;


    client_manager_broadcast(
        &client->server->clients,
        packet);
}

void handle_private(
    Client *client,
    const Packet *packet)
{
    printf("[PM] %s -> %s : %s\n",
           packet->sender,
           packet->receiver,
           packet->payload);
}

#include "../../shared/include/network.h"

void handle_ping(
    Client *client,
    const Packet *packet)
{
    Packet reply;

    packet_init(&reply);

    reply.type = PKT_PONG;

    send_packet(client->socket,
                &reply);
}

void handle_disconnect(
    Client *client,
    const Packet *packet)
{
    printf("%s disconnected\n",
           client->username);
}

void handle_unknown(
    Client *client,
    const Packet *packet)
{
    printf("Unknown packet %d\n",
           packet->type);
}

