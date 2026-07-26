#include "../include/terminal.h"
#include "../include/client.h"
#include "../include/ui.h"
#include "../include/config.h"

#include "../../shared/include/packet.h"
#include "../../shared/include/network.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <getopt.h>
#include <arpa/inet.h>

static int valid_ip(const char *ip)
{
    struct sockaddr_in sa;

    return inet_pton(AF_INET, ip, &sa.sin_addr);
}

static void print_help(void) {

    printf("Onimitsu Client\n\n");

    printf("Usage:\n");
    printf("  onimitsu_client [options]\n\n");

    printf("Options:\n");
    printf("  --help                    Show this help\n");
    printf("  --setip <IP>              Change server IP\n");
    printf("  --setport <PORT>          Change server port\n");
    printf("  --config <FILENAME>       Change config file\n");
    printf("  --username <USERNAME>     Change or Set username\n");
}

int main(int argc, char *argv[])
{
    char config_file[256] = CONFIG_FILE;
    
    ClientConfig config;
    memset(&config, 0, sizeof(config));
    config_load(&config, config_file);

    static struct option options[] = {

        {"help",    no_argument,       0, 'h'},
        {"setip",   required_argument, 0, 'i'},
        {"setport", required_argument, 0, 'p'},
        {"config", required_argument, 0, 'c'},
        {"username", required_argument, 0, 'u'},
        {0,0,0,0}
    };

    int opt;

    while((opt = getopt_long(argc, argv, "", options, NULL)) != -1) {

        switch(opt){
            case 'h':
                print_help();
                return 0;
            
            case 'i':
                
                if(!valid_ip(optarg)) {
                    
                    printf("Invalid IP address\n");

                    return 1;
                }

                strncpy(config.host, optarg, sizeof(config.host)-1);

                config_save(&config, config_file);

                printf("Server IP updated to %s\n", config.host);

                break;
            
            case 'p': {
                int port = atoi(optarg);

                if(port < 1 || port > 65535) {

                    printf("INVALID port\n");

                    return 1;
                }

                config.port = port;

                config_save(&config, config_file);

                printf("Server port updated to %d\n", config.port);

                break;
            }

            case 'c':
                strncpy(config_file, optarg, sizeof(config_file)-1);

                config_file[sizeof(config_file)-1] = '\0';

                config_load(&config, config_file);

                break;
            
            case 'u':
                strncpy(config.username,
                        optarg,
                        sizeof(config.username)-1);

                config.username[
                    sizeof(config.username)-1
                ] = '\0';

                config_save(&config,
                            config_file);

                printf("Username updated to %s\n",
                    config.username);
                
                break;

            default:
                return 1;
        }
    }

    OnimitsuClient client;

    memset(&client,
           0,
           sizeof(client));

    if(strlen(config.username) > 0){
        strncpy(client.username,
                config.username,
                sizeof(client.username)-1);

        client.username[
            sizeof(client.username)-1
        ] = '\0';
    }

    pthread_mutex_init(
        &client.terminal_mutex,
        NULL);

    ui_init();
    ui_print_banner();
    ui_boot_sequence();

    if(strlen(client.username) == 0)
    {
        printf("Username: ");

        fgets(client.username,
            sizeof(client.username),
            stdin);

        client.username[
            strcspn(client.username,"\n")
        ] = 0;
    }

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