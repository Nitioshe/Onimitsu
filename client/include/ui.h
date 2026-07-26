#ifndef ONIMITSU_UI_H
#define ONIMITSU_UI_H


#include "client.h"


void ui_init();

void ui_boot_sequence();

void ui_check(
    const char *name,
    int result);

void ui_clear_line();


void ui_print_banner();


void ui_print_message(
    Packet *packet);


void ui_print_prompt(
    OnimitsuClient *client);


#endif