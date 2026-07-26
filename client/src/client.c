#include "../include/client.h"
#include "../include/ui.h"
#include "../../shared/include/network.h"
#include "../include/terminal.h"

#include <arpa/inet.h>

#include <stdio.h>
#include <string.h>
#include <unistd.h>


int client_connect(
    OnimitsuClient *client,
    const char *host,
    int port)
{
    client->socket =
        socket(AF_INET,
               SOCK_STREAM,
               0);


    if(client->socket < 0)
        return -1;


    struct sockaddr_in server;


    memset(&server,
           0,
           sizeof(server));


    server.sin_family = AF_INET;

    server.sin_port =
        htons(port);


    inet_pton(AF_INET,
              host,
              &server.sin_addr);

    printf("[NET ] Connecting to %s:%d\n",
            host,
            port);

    if(connect(client->socket,
               (struct sockaddr *)&server,
               sizeof(server)) < 0)
    {
        printf("[ OK ] TCP channel established\n");
        return -1;
    } else {
        /*printf("[FAIL] Unable to connect\n");*/
    }


    client->running = 1;


    return 0;
}



void *client_receive_thread(void *arg)
{
    OnimitsuClient *client =
        (OnimitsuClient *)arg;


    Packet packet;


    while(client->running)
    {
        if(recv_packet(client->socket,
                       &packet) != 0)
        {
            break;
        }


        pthread_mutex_lock(
            &client->terminal_mutex);


        /*
         * Efface uniquement
         * la ligne actuelle
         */
        ui_clear_line();


        /*
         * Affiche le message reçu
         */
        ui_print_message(
            &packet);

        terminal_restore_line();

        /*
         * On ne remet plus
         * le prompt ici.
         * Le thread principal
         * le contrôle.
         */


        pthread_mutex_unlock(
            &client->terminal_mutex);
    }


    client->running = 0;


    return NULL;
}



int client_send_message(
    OnimitsuClient *client,
    const char *message)
{
    Packet packet;


    packet_make_message(
        &packet,
        client->username,
        message);



    return send_packet(
        client->socket,
        &packet);
}