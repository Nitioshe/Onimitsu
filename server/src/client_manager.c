#include "../include/client_manager.h"

#include "../../shared/include/network.h"

#include <string.h>
#include <stdio.h>


void client_manager_init(ClientManager *manager)
{
    memset(manager,
           0,
           sizeof(ClientManager));


    pthread_mutex_init(
        &manager->mutex,
        NULL);
}


int client_manager_add(
    ClientManager *manager,
    Client *client)
{
    if(manager == NULL || client == NULL)
        return -1;


    pthread_mutex_lock(&manager->mutex);

        /* Vérifie si le client est déjà présent */
    for(int i = 0; i < manager->count; i++){
        if(manager->clients[i] == client)
        {
            pthread_mutex_unlock(&manager->mutex);
            printf("[CLIENT MANAGER] %s already registered\n",
                   client->username);

            return 0;
        }
    }


    if(manager->count >= MAX_CLIENTS)
    {
        pthread_mutex_unlock(
            &manager->mutex);

        return -1;
    }


    manager->clients[manager->count] = client;

    manager->count++;


    pthread_mutex_unlock(
        &manager->mutex);


    printf("[CLIENT MANAGER] Added %s\n",
           client->username);


    return 0;
}



void client_manager_remove(
    ClientManager *manager,
    Client *client)
{
    if(manager == NULL || client == NULL)
        return;


    pthread_mutex_lock(
        &manager->mutex);


    for(int i = 0; i < manager->count; i++)
    {
        if(manager->clients[i] == client)
        {
            for(int j = i; j < manager->count - 1; j++)
            {
                manager->clients[j] =
                manager->clients[j + 1];
            }


            manager->count--;

            break;
        }
    }


    pthread_mutex_unlock(
        &manager->mutex);


    printf("[CLIENT MANAGER] Removed\n");
}



Client *client_manager_find(
    ClientManager *manager,
    const char *username)
{
    if(manager == NULL || username == NULL)
        return NULL;


    Client *result = NULL;


    pthread_mutex_lock(
        &manager->mutex);


    for(int i = 0; i < manager->count; i++)
    {
        Client *client =
            manager->clients[i];


        if(strcmp(client->username,
                  username) == 0)
        {
            result = client;
            break;
        }
    }


    pthread_mutex_unlock(
        &manager->mutex);


    return result;
}



void client_manager_broadcast(
    ClientManager *manager,
    const Packet *packet)
{
    if(manager == NULL || packet == NULL)
        return;


    pthread_mutex_lock(
        &manager->mutex);


    for(int i = 0; i < manager->count; i++)
    {
        Client *client =
            manager->clients[i];


        if(client->authenticated)
        {
            send_packet(
                client->socket,
                packet);
        }
    }


    pthread_mutex_unlock(
        &manager->mutex);
}