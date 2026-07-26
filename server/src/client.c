#include "../include/client.h"
#include "../include/dispatcher.h"

#include "../../shared/include/network.h"
#include "../../shared/include/packet.h"

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>


void *client_thread(void *arg)
{
    Client *client = (Client *)arg;

    printf("[DEBUG] client server = %p\n",
       client->server);

    /*
     * Initialisation des informations temporelles
     */
    client->connected_time = time(NULL);
    client->last_activity = time(NULL);

    printf("[+] New client thread (%d)\n",
           client->socket);


    Packet packet;


    while (1)
    {
        int result = recv_packet(client->socket,
                                 &packet);

        printf("[DEBUG] recv_packet result = %d\n",
               result);


        if (result != 0)
        {
            break;
        }


        printf("[DEBUG] Packet received\n");
        
        printf("type = %s (%d)\n", protocol_type_name(packet.type), packet.type);


        packet_dispatch(client,
                        &packet);
    }


    printf("[-] Client disconnected (%d)\n",
           client->socket);


    close(client->socket);

    free(client);


    return NULL;
}