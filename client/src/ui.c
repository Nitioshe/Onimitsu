#include "../include/ui.h"

#include <stdio.h>
#include <unistd.h>
#include <time.h>


#define GREEN "\033[32m"
#define PURPLE "\033[35m"
#define CYAN  "\033[36m"
#define RED   "\033[31m"
#define RESET "\033[0m"


void ui_init()
{
    printf("\033[2J");
    printf("\033[H");
}

static void ui_time()
{
    time_t now;

    time(&now);


    struct tm *tm =
        localtime(&now);


    printf("[%02d:%02d:%02d] ",
           tm->tm_hour,
           tm->tm_min,
           tm->tm_sec);
}

void ui_clear_line()
{
    printf("\33[2K\r");
    fflush(stdout);
}



void ui_print_banner()
{
    printf(GREEN);

    printf(
"\n"
"╔══════════════════════════════════════════════════════════════════════════════════════╗\n"
"║                                                                                      ║\n"
"║        ░██████              ░██                ░██   ░██                             ║\n"
"║       ░██   ░██                                      ░██                             ║\n"
"║      ░██     ░██ ░████████  ░██░█████████████  ░██░████████  ░███████  ░██    ░██    ║\n"
"║      ░██     ░██ ░██    ░██ ░██░██   ░██   ░██ ░██   ░██    ░██        ░██    ░██    ║\n"
"║      ░██     ░██ ░██    ░██ ░██░██   ░██   ░██ ░██   ░██     ░███████  ░██    ░██    ║\n"
"║       ░██   ░██  ░██    ░██ ░██░██   ░██   ░██ ░██   ░██           ░██ ░██   ░███    ║\n"
"║        ░██████   ░██    ░██ ░██░██   ░██   ░██ ░██    ░████  ░███████   ░█████░██    ║\n"                                                                        
"║                                                                                      ║\n"
"║                                     CHAT TERMINAL                                    ║\n"
"║                                                                                      ║\n"
"╚══════════════════════════════════════════════════════════════════════════════════════╝\n"
"\n"
    );


    printf(RESET);
}

void ui_check(
    const char *name,
    int result)
{
    if(result)
    {
        printf(
        GREEN
        "[ OK ] %s\n"
        RESET,
        name);
    }
    else
    {
        printf(
        RED
        "[FAIL] %s\n"
        RESET,
        name);
    }
}

void ui_boot_sequence()
{
    printf(GREEN);


    printf("[BOOT] ONIMITSU CLIENT START\n\n");


    ui_check(
        "Terminal subsystem",
        1);


    ui_check(
        "Memory allocation",
        1);


    ui_check(
        "Packet protocol",
        1);


    ui_check(
        "Thread system",
        1);

    printf("\n");


    printf(RESET);
}



void ui_print_message(
    Packet *packet)
{
    if(packet->type == PKT_SERVER_MESSAGE)
    {
        ui_time();
        printf(CYAN
               "[SERVER] %s\n"
               RESET,
               packet->payload);
    }
    else
    {
        ui_time();
        printf(PURPLE
               "[%s] %s\n"
               RESET,
               packet->sender,
               packet->payload);
    }
}



void ui_print_prompt(
    OnimitsuClient *client)
{
    printf(
        GREEN
        "%s@onimitsu> "
        RESET,
        client->username);


    fflush(stdout);
}

