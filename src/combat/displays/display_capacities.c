/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_capacities.c
*/

#include "capacity.h"
#include "combat.h"

static void display_capa_selected(display_t *display, combat_t *info,
    int i)
{
    if (info->capa_pressed - 3 == i) {
        sfSprite_setPosition(display->tab[TURN_CHOOSE].sprite,
            (sfVector2f){CAPA_POS_COMBAT[i].x - 20,
            CAPA_POS_COMBAT[i].y + 80});
        sfRenderWindow_drawSprite(display->window,
            display->tab[TURN_CHOOSE].sprite, NULL);
    }
}

void display_capacities_combat(display_t *display, combat_t *info)
{
    sfSprite *capa = sfSprite_create();
    sfTexture *texture = NULL;

    sfSprite_setScale(capa, (sfVector2f){5, 5});
    for (int i = 0; i < NB_CAPA_BY_ENTITY; ++i) {
        texture = sfTexture_createFromFile(CAPA_DISP_PATH
            [info->field[info->turn]->capacities[i]], NULL);
        sfSprite_setTexture(capa, texture, sfTrue);
        sfSprite_setPosition(capa, CAPA_POS_COMBAT[i]);
        sfRenderWindow_drawSprite(display->window, capa, NULL);
        sfTexture_destroy(texture);
        display_capa_selected(display, info, i);
    }
    sfSprite_destroy(capa);
}
