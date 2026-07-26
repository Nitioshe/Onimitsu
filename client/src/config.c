#include "../include/config.h"


#include <stdio.h>
#include <string.h>


int config_load(
    ClientConfig *config,
    const char *filename)
{
    strcpy(config->host,
           DEFAULT_HOST);


    config->port =
        DEFAULT_PORT;



    FILE *file = fopen(filename, "r");


    if(!file)
        return -1;



    char line[128];


    while(fgets(line,
                sizeof(line),
                file))
    {

        if(strncmp(line,
                   "host=",
                   5) == 0)
        {
            sscanf(line + 5,
                   "%63s",
                   config->host);
        }


        if(strncmp(line,
                   "port=",
                   5) == 0)
        {
            sscanf(line + 5,
                   "%d",
                   &config->port);
        }
    
        if(strncmp(line,
                    "username=",
                    9) == 0)
        {
            sscanf(line + 9,
                "%63s",
                config->username);
        }
    }


    fclose(file);


    return 0;
}

int config_save(
    ClientConfig *config,
    const char *filename)
{
    FILE *file =
        fopen(filename, "w");

    if(!file)
        return -1;

    fprintf(file,
            "[SERVER]\n\n");

    fprintf(file,
            "host=%s\n",
            config->host);

    fprintf(file,
            "port=%d\n",
            config->port);

    fprintf(file,
            "\n[CLIENT]\n\n");

    fprintf(file,
            "username=%s\n",
            config->username);

    fclose(file);

    return 0;
}