#include "../include/boot.h"

#include <stdio.h>
#include <unistd.h>


#define GREEN "\033[32m"
#define CYAN  "\033[36m"
#define RED   "\033[31m"
#define RESET "\033[0m"


static void boot_check(
    const char *name)
{
    printf(
        GREEN
        "[ OK ] "
        RESET
        "%s\n",
        name);

    usleep(150000);
}



void server_boot_sequence()
{
    printf("\n");

    printf(
    CYAN
    "[ ONIMITSU CORE BOOT ]\n"
    RESET);


    printf("\n");


    boot_check(
        "Loading configuration");


    boot_check(
        "Initializing memory layer");


    boot_check(
        "Starting network subsystem");


    boot_check(
        "Loading packet protocol");


    boot_check(
        "Initializing client manager");


    boot_check(
        "Starting thread engine");


    printf("\n");


    printf(
    GREEN
    "[ READY ] ONIMITSU SERVER ONLINE\n"
    RESET);


    printf("\n");
}