#include "../include/terminal.h"
#include "../include/client.h"
#include "../include/ui.h"
#include "../include/config.h"

#include "../../shared/include/packet.h"
#include "../../shared/include/network.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>


int main()
{
    ClientConfig config;
    config_load(&config);

    OnimitsuClient client;

    memset(&client,
           0,
           sizeof(client));

    pthread_mutex_init(
        &client.terminal_mutex,
        NULL);

    ui_init();
    ui_print_banner();
    ui_boot_sequence();

    printf("Username: ");

    fgets(client.username,
          sizeof(client.username),
          stdin);

    client.username[
        strcspn(client.username,"\n")
    ] = 0;

    if(client_connect(&client, config.host, config.port) != 0)
    {
        printf("[ERROR] Connection failed\n");
        return 1;
    }

    printf("\033]0;ONIMITSU - %s\007",
           client.username);

    printf("[CONFIG] Server : %s:%d\n",
            config.host,
            config.port);

    Packet login;

    packet_make_login(
        &login,
        client.username);


    send_packet(
        client.socket,
        &login);


    pthread_create(
        &client.receive_thread,
        NULL,
        client_receive_thread,
        &client);


    /*
     * Passage en mode terminal interactif
     */
    terminal_enable_raw();

    char buffer[256];
    char prompt[64];

    snprintf(prompt,
             sizeof(prompt),
             "%s@onimitsu> ",
             client.username);

    while(client.running)
    {

        terminal_set_prompt(prompt);
        terminal_refresh();

        if(terminal_read_line(
                buffer,
                sizeof(buffer)) != 0)
        {
            break;
        }

        if(strcmp(buffer,
                  "/quit") == 0)
        {
            Packet disconnect;

            packet_make_disconnect(
                &disconnect,
                client.username);

            send_packet(
                client.socket,
                &disconnect);

            break;
        }

        if(strlen(buffer) > 0)
        {
            client_send_message(
                &client,
                buffer);
        }
    }

    client.running = 0;

    terminal_disable_raw();

    close(client.socket);

    pthread_join(
        client.receive_thread,
        NULL);

    pthread_mutex_destroy(
        &client.terminal_mutex);

    return 0;
}