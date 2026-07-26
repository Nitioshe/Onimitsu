#include "../include/terminal.h"


#include <termios.h>
#include <unistd.h>

#include <stdio.h>
#include <string.h>


static struct termios original;


static char current_prompt[64];

static char current_buffer[256];

static size_t current_length = 0;



void terminal_enable_raw()
{
    tcgetattr(
        STDIN_FILENO,
        &original);


    struct termios raw =
        original;


    raw.c_lflag &=
        ~(ICANON | ECHO);


    tcsetattr(
        STDIN_FILENO,
        TCSANOW,
        &raw);
}



void terminal_disable_raw()
{
    tcsetattr(
        STDIN_FILENO,
        TCSANOW,
        &original);
}



void terminal_set_prompt(
    const char *prompt)
{
    strncpy(
        current_prompt,
        prompt,
        sizeof(current_prompt)-1);
}



void terminal_refresh()
{
    printf("\r\033[K");

    printf("%s%s",
           current_prompt,
           current_buffer);

    fflush(stdout);
}



void terminal_restore_line()
{
    terminal_refresh();
}



int terminal_read_line(
    char *buffer,
    size_t size)
{
    char c;


    current_length = 0;

    memset(current_buffer,
           0,
           sizeof(current_buffer));



    terminal_refresh();



    while(1)
    {
        if(read(STDIN_FILENO,
                &c,
                1) <= 0)
        {
            return -1;
        }



        if(c == '\n')
        {
            printf("\r\033[K");

            fflush(stdout);

            strncpy(buffer,
                    current_buffer,
                    size-1);

            current_buffer[0] = 0;
            current_length = 0;

            return 0;
        }



        if(c == 127)
        {
            if(current_length > 0)
            {
                current_length--;

                current_buffer[
                    current_length
                ] = 0;


                terminal_refresh();
            }


            continue;
        }



        if(current_length <
           sizeof(current_buffer)-1)
        {
            current_buffer[
                current_length++
            ] = c;


            current_buffer[
                current_length
            ] = 0;


            terminal_refresh();
        }
    }
}