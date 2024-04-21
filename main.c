/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** main.c
*/

#include "game.h"
#include "sprites.h"
#include "my.h"

int main(void)
{
    setup_logs_file();
    return game_launcher();
}
