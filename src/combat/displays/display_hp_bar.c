/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_hp_bar.c
*/

#include "combat.h"
#include <stdio.h>

static void change_hp_pos(combat_t *info, sprite_t *sprites, int i)
{
    sfVector2f pos = sfSprite_getPosition(info->field[i]->
        display[COMBAT_STATE]->sprite);
    sfVector2f monster = (sfVector2f){pos.x - 119 + (128 - COMBAT_ANIMATION
        [info->field[info->turn]->id][IDLE].frame_x), pos.y + 380 - (128
        - COMBAT_ANIMATION[info->field[info->turn]->id][IDLE].frame_x) * 3};
    sfVector2f ally = (sfVector2f){pos.x + 99 - (128 - COMBAT_ANIMATION
        [info->field[info->turn]->id][IDLE].frame_x), pos.y + 380 - (128
        - COMBAT_ANIMATION[info->field[info->turn]->id][IDLE].frame_x) * 3};

    if (i < NB_ENTITY_SQUAD) {
        sfSprite_setPosition(sprites[HP_BAR_1].sprite, (sfVector2f)
            {ally.x - 7, ally.y - 124});
        sfSprite_setPosition(sprites[RED_BAR].sprite, ally);
        sfSprite_setPosition(sprites[GREEN_BAR].sprite, ally);
    } else {
        sfSprite_setPosition(sprites[HP_BAR_1].sprite, (sfVector2f)
            {monster.x - 4, monster.y - 124});
        sfSprite_setPosition(sprites[RED_BAR].sprite, monster);
        sfSprite_setPosition(sprites[GREEN_BAR].sprite, monster);
    }
}

static void change_lvl_pos(combat_t *info, sfText *lvl, int i)
{
    sfVector2f pos = sfSprite_getPosition(info->field[i]->
        display[COMBAT_STATE]->sprite);
    sfVector2f monster = (sfVector2f){pos.x - 119 + (128 - COMBAT_ANIMATION
        [info->field[info->turn]->id][IDLE].frame_x), pos.y + 380 - (128
        - COMBAT_ANIMATION[info->field[info->turn]->id][IDLE].frame_x) * 3};
    sfVector2f ally = (sfVector2f){pos.x + 99 - (128 - COMBAT_ANIMATION
        [info->field[info->turn]->id][IDLE].frame_x), pos.y + 380 - (128
        - COMBAT_ANIMATION[info->field[info->turn]->id][IDLE].frame_x) * 3};

    if (i < NB_ENTITY_SQUAD) {
        sfText_setPosition(lvl, (sfVector2f){ally.x - 2, ally.y - 150});
    } else {
        sfText_setPosition(lvl, (sfVector2f){monster.x, monster.y - 150});
    }
}

void display_lvl_combat(display_t *display, combat_t *info)
{
    sfVector2f pos;
    sfText *lvl = NULL;
    sfFont *font = sfFont_createFromFile(FONT);
    char str_lvl[100];

    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL) {
            lvl = sfText_create();
            sprintf(str_lvl, "%d", info->field[i]->level);
            sfText_setString(lvl, str_lvl);
            change_lvl_pos(info, lvl, i);
            sfText_setFont(lvl, font);
            sfText_setCharacterSize(lvl, 25);
            sfText_setOutlineThickness(lvl, 2);
            sfText_setOutlineColor(lvl, sfBlack);
            sfRenderWindow_drawText(display->window, lvl, NULL);
            sfText_destroy(lvl);
        }
    }
    sfFont_destroy(font);
}

static int get_actual_hp(entity_t *entity)
{
    int act_hp = entity->stats->HP + entity->mod->HP;

    if (act_hp < 0)
        return 0;
    return act_hp;
}

void display_health_bar(sfRenderWindow *window, sprite_t *sprites,
    combat_t *info)
{
    double act_hp = 0;
    sfVector2f ratio = {0, 0};

    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL) {
            sfSprite_setScale(sprites[HP_BAR_1].sprite, (sfVector2f){2, 2});
            change_hp_pos(info, sprites, i);
            act_hp = get_actual_hp(info->field[i]);
            ratio = (sfVector2f){(act_hp / info->field[i]->stats->HP)
                * 0.4, 1 * 0.6};
            sfSprite_setRotation(sprites[RED_BAR].sprite, -90);
            sfSprite_setRotation(sprites[GREEN_BAR].sprite, -90);
            sfSprite_setScale(sprites[RED_BAR].sprite, (sfVector2f){0.4, 0.6});
            sfSprite_setScale(sprites[GREEN_BAR].sprite, ratio);
            sfRenderWindow_drawSprite(window, sprites[HP_BAR_1].sprite, NULL);
            sfRenderWindow_drawSprite(window, sprites[RED_BAR].sprite, NULL);
            sfRenderWindow_drawSprite(window, sprites[GREEN_BAR].sprite, NULL);
        }
    }
}
