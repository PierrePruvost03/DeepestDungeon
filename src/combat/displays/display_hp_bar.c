/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** display_hp_bar.c
*/

#include "combat.h"

static void change_hp_pos(combat_t *info, sprite_t *sprites, int i)
{
    sfVector2f pos = sfSprite_getPosition(info->field[i]->
        display[COMBAT_STATE]->sprite);
    sfVector2f monster = (sfVector2f){pos.x - 119 + (128 - COMBAT_ANIMATION
        [info->field[info->turn]->id][IDLE].frame_x), pos.y + 370 - (128
        - COMBAT_ANIMATION[info->field[info->turn]->id][IDLE].frame_x) * 3};
    sfVector2f ally = (sfVector2f){pos.x + 99 - (128 - COMBAT_ANIMATION
        [info->field[info->turn]->id][IDLE].frame_x), pos.y + 370 - (128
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

void display_health_bar(sfRenderWindow *window, sprite_t *sprites,
    combat_t *info)
{
    double act_hp = 0;
    sfVector2f ratio = {0, 0};

    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL) {
            sfSprite_setScale(sprites[HP_BAR_1].sprite, (sfVector2f){2, 2});
            change_hp_pos(info, sprites, i);
            act_hp = info->field[i]->stats->HP + info->field[i]->mod->HP;
            if (act_hp < 0)
                act_hp = 0;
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
