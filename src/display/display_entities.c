/*
** EPITECH PROJECT, 2024
** display_entitites
** File description:
** functions to display player/pnjs in game rpg
*/

#include "entity.h"

void display_player(sfRenderWindow *window, entity_t *player)
{
    sfTime time;

    time = sfClock_getElapsedTime(player->clock);
    if (time.microseconds > 500000) {
        if (player->rect.left + 32 > 96)
            player->rect.left = 0;
        else
            player->rect.left += 32;
        sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
            player->rect);
        sfClock_restart(player->clock);
    }
    sfRenderWindow_drawSprite(window, player->display[EXPLO_STATE]->sprite,
        NULL);
}
