/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** main.c
*/

#include <string.h>

#include "game.h"
#include "sprites.h"
#include "my.h"

static int check_env(char **env)
{
    char **line = NULL;

    if (env == NULL)
        return 84;
    for (int k = 0; env[k] != NULL; k++) {
        line = my_str_to_word_arr(env[k], '=');
        if (strcmp(line[0], "DISPLAY") == 0)
            return 0;
    }
    free(line);
    return 84;
}

int main(int ac, char **av, char **env)
{
    if (check_env(env) == 84)
        return 84;
    setup_logs_file();
    return game_launcher();
}
