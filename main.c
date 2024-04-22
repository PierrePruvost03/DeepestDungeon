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

    logs(SUCCESS, "Checking environment...");
    if (env == NULL) {
        logs(ERROR, "Environment missing");
        return 84;
    }
    logs(SUCCESS, "Environment OK");
    logs(SUCCESS, "Checking display...");
    for (int k = 0; env[k] != NULL; k++) {
        line = my_str_to_word_arr(env[k], '=');
        if (strcmp(line[0], "DISPLAY") == 0) {
            logs(SUCCESS, "Display OK");
            return 0;
        }
    }
    free(line);
    logs(ERROR, "Display missing");
    return 84;
}

int main(int ac, char **av, char **env)
{
    setup_logs_file();
    if (check_env(env) == 84)
        return 84;
    return game_launcher();
}
