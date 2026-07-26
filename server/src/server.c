#include "../include/server.h"
#include "../include/client.h"
#include "../include/server_config.h"
#include "../include/boot.h"

#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>
#include <time.h>


int server_start(uint16_t port)
{
    Server server;


    memset(&server,
           0,
           sizeof(Server));


    /*
     * Chargement configuration serveur
     */
    ServerConfig config;


    if(server_config_load(&config) != 0)
    {
        printf("[WARN] Unable to load server.conf\n");

        strncpy(config.host,
                DEFAULT_SERVER_HOST,
                sizeof(config.host));

        config.port = port;
    }

    server_boot_sequence();

    printf("[CONFIG] Server : %s:%d\n",
           config.host,
           config.port);



    /*
     * Initialisation gestionnaire clients
     */
    client_manager_init(
        &server.clients);



    int server_fd;


    struct sockaddr_in address;



    server_fd =
        socket(AF_INET,
               SOCK_STREAM,
               0);



    if(server_fd < 0)
    {
        perror("socket");
        return -1;
    }



    int opt = 1;


    setsockopt(
        server_fd,
        SOL_SOCKET,
        SO_REUSEADDR,
        &opt,
        sizeof(opt));



    memset(&address,
           0,
           sizeof(address));



    address.sin_family =
        AF_INET;



    /*
     * Adresse d'écoute
     */
    if(inet_pton(
            AF_INET,
            config.host,
            &address.sin_addr) <= 0)
    {
        printf("[WARN] Invalid host, using 0.0.0.0\n");

        address.sin_addr.s_addr =
            INADDR_ANY;
    }



    address.sin_port =
        htons(config.port);



    if(bind(server_fd,
            (struct sockaddr *)&address,
            sizeof(address)) < 0)
    {
        perror("bind");

        close(server_fd);

        return -1;
    }



    if(listen(server_fd,
              MAX_CLIENTS) < 0)
    {
        perror("listen");

        close(server_fd);

        return -1;
    }



    printf("\n");
    printf("===============================================================\n");
    printf("           ╭─╮╭╮╷╷╭┬╮╷╶┬╴╭─╮╷ ╷   ╭─╮╭─╴╭─╮╷ ╷╭─╴╭─╮           \n");
    printf("           │ ││╰┤│││││ │ ╰─╮│ │   ╰─╮├╴ ├┬╯│╭╯├╴ ├┬╯           \n");
    printf("           ╰─╯╵ ╵╵╵ ╵╵ ╵ ╰─╯╰─╯   ╰─╯╰─╴╵╰╴╰╯ ╰─╴╵╰╴ v0.1      \n");
    printf("===============================================================\n");
    printf("\n");

    printf("[ OK ] Listening on %s:%d\n",
           config.host,
           config.port);



    while(1)
    {

        Client *client =
            malloc(sizeof(Client));



        if(!client)
            continue;



        memset(client,
               0,
               sizeof(Client));



        client->server =
            &server;



        socklen_t len =
            sizeof(client->address);



        client->socket =
            accept(
                server_fd,
                (struct sockaddr *)&client->address,
                &len);



        if(client->socket < 0)
        {
            free(client);

            continue;
        }



        client->authenticated = 0;


        memset(client->username,
               0,
               USERNAME_LENGTH);



        /*
         * Initialisation timestamps
         */
        client->connected_time =
            time(NULL);


        client->last_activity =
            time(NULL);



        printf("[+] %s connected\n",
               inet_ntoa(client->address.sin_addr));



        /*
         * Ajout au manager
         */
        /*client_manager_add(
            &server.clients,
            client);*/



        pthread_create(
            &client->thread,
            NULL,
            client_thread,
            client);



        pthread_detach(
            client->thread);
    }



    close(server_fd);


    return 0;
}