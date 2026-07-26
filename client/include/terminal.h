#ifndef ONIMITSU_TERMINAL_H
#define ONIMITSU_TERMINAL_H


#include <stddef.h>


void terminal_enable_raw();

void terminal_disable_raw();

void terminal_set_prompt(const char *prompt);

void terminal_refresh();

int terminal_read_line(char *buffer, size_t size);

void terminal_restore_line();

#endif