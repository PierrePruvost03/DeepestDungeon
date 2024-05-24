/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>
#include <stdio.h>
#include <math.h>

#include "my.h"
#include "game.h"
#include "entity.h"
#include "items.h"
#include "inventory.h"

static void display_health_bar(sfRenderWindow *window, sprite_t *sprites,
    entity_t *member, int nb)
{
    double act_hp = member->stats->HP + member->mod->HP;
    sfVector2f ratio = {(act_hp / member->stats->HP) / 1.2, 1 / 1.2};
    sfVector2f pos = MEMBER_POS[nb];

    if (act_hp <= 0) {
        ratio.x = 0;
        act_hp = 0;
    }
    pos.y += HP_BAR_OFST.y;
    pos.x += HP_BAR_OFST.x;
    sfSprite_setRotation(sprites[RED_BAR].sprite, 0);
    sfSprite_setRotation(sprites[GREEN_BAR].sprite, 0);
    sfSprite_setPosition(sprites[RED_BAR].sprite, pos);
    sfSprite_setPosition(sprites[GREEN_BAR].sprite, pos);
    sfSprite_setScale(sprites[GREEN_BAR].sprite, ratio);
    sfSprite_setScale(sprites[RED_BAR].sprite,
        (sfVector2f){1.0 / 1.2, 1.0 / 1.2});
    sfRenderWindow_drawSprite(window, sprites[RED_BAR].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[GREEN_BAR].sprite, NULL);
}

static void display_xp_bar(sfRenderWindow *window, sprite_t *sprites,
    entity_t *member, int nb)
{
    double next_xp = (XP_TO_LVL_UP * pow(RATIO_XP_LVL_UP, member->level));
    sfVector2f ratio = {((double)member->xp / next_xp) / 1.2, 1 / 1.2};
    sfVector2f pos = MEMBER_POS[nb];

    pos.y += XP_BAR_OFST.y;
    pos.x += XP_BAR_OFST.x;
    sfSprite_setRotation(sprites[GREY_BAR].sprite, 0);
    sfSprite_setRotation(sprites[BLUE_BAR].sprite, 0);
    sfSprite_setPosition(sprites[GREY_BAR].sprite, pos);
    sfSprite_setPosition(sprites[BLUE_BAR].sprite, pos);
    sfSprite_setScale(sprites[BLUE_BAR].sprite, ratio);
    sfSprite_setScale(sprites[GREY_BAR].sprite,
        (sfVector2f){1.0 / 1.2, 1.0 / 1.2});
    sfRenderWindow_drawSprite(window, sprites[GREY_BAR].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[BLUE_BAR].sprite, NULL);
}

static void display_level(sfRenderWindow *window, sfText *text,
    entity_t *member, int nb)
{
    sfVector2f pos = (sfVector2f){MEMBER_POS[nb].x + LVL_OFST.x,
        MEMBER_POS[nb].y + LVL_OFST.y};
    char str[256];

    sfText_setCharacterSize(text, STATS_SIZE);
    sprintf(str, "LVL : %i", member->level);
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(window, text, NULL);
}

static void display_hp(sfRenderWindow *window, sfText *text,
    entity_t *member, int nb)
{
    int max_hp = member->stats->HP;
    int act_hp = max_hp + member->mod->HP;
    sfVector2f pos = (sfVector2f){MEMBER_POS[nb].x + HP_OFST.x,
        MEMBER_POS[nb].y + HP_OFST.y};
    char str[256];

    sfText_setCharacterSize(text, STATS_LITTLE_SIZE);
    sprintf(str, "HP : %i / %i", act_hp, max_hp);
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(window, text, NULL);
}

static void display_xp(sfRenderWindow *window, sfText *text,
    entity_t *member, int nb)
{
    sfVector2f pos = (sfVector2f){MEMBER_POS[nb].x + XP_OFST.x,
        MEMBER_POS[nb].y + XP_OFST.y};
    char str[256];

    sprintf(str, "XP : %i / %i", member->xp,
        (XP_TO_LVL_UP * (int)pow(RATIO_XP_LVL_UP, member->level + 1)));
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(window, text, NULL);
}

static void display_hp_xp(sfRenderWindow *window, sfText *text,
    entity_t *member, int nb)
{
    display_level(window, text, member, nb);
    display_hp(window, text, member, nb);
    display_xp(window, text, member, nb);
}

static void display_item(sfRenderWindow *window, sprite_t *sprites,
    entity_t *member, int nb)
{
    sfVector2f pos = MEMBER_POS[nb];

    if (member->item != -1) {
        sfSprite_setScale(sprites[ITEM_SPRITE[member->item]].sprite,
            (sfVector2f){1, 1});
        sfSprite_setPosition(sprites[ITEM_SPRITE[member->item]].sprite,
            (sfVector2f){pos.x + ITEM_OFST.x, pos.y + ITEM_OFST.y});
        sfRenderWindow_drawSprite(window,
            sprites[ITEM_SPRITE[member->item]].sprite, NULL);
        sfSprite_setScale(sprites[ITEM_SPRITE[member->item]].sprite,
            (sfVector2f){2, 2});
    }
}

static void display_case(sfRenderWindow *window, sprite_t *sprites, int nb,
    int *selection)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);
    int inside = false;
    sfIntRect rect;

    if (pos.x - MEMBER_POS[nb].x >= 0 && pos.x - MEMBER_POS[nb].x <= 460 &&
        pos.y - MEMBER_POS[nb].y >= 0 && pos.y - MEMBER_POS[nb].y <= 111)
        inside = true;
    rect = get_rect(MEMBER_ICON, 0);
    sfSprite_setTextureRect(sprites[MEMBER_ICON].sprite, rect);
    if (inside == true) {
        rect = get_rect(MEMBER_ICON, 1);
        sfSprite_setTextureRect(sprites[MEMBER_ICON].sprite, rect);
    }
    if (selection[0] == nb) {
        rect = get_rect(MEMBER_ICON, 2);
        sfSprite_setTextureRect(sprites[MEMBER_ICON].sprite, rect);
    }
    sfSprite_setPosition(sprites[MEMBER_ICON].sprite, MEMBER_POS[nb]);
    sfRenderWindow_drawSprite(window, sprites[MEMBER_ICON].sprite, NULL);
}

void display_squad(display_t *display, entity_t *player, sfText *text,
    int *selection)
{
    sfRenderWindow *window = display->window;
    sprite_t *sprites = display->tab;
    sfVector2f pos = {10, 0};

    for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (player->squad[k] != NULL) {
            display_case(window, sprites, k, selection);
            sfText_setString(text, player->squad[k]->name);
            sfText_setCharacterSize(text, NAME_SIZE);
            pos = MEMBER_POS[k];
            pos = (sfVector2f){pos.x + NAME_OFST.x, pos.y + NAME_OFST.y};
            sfText_setPosition(text, pos);
            sfRenderWindow_drawText(window, text, NULL);
            display_health_bar(window, sprites, player->squad[k], k);
            display_xp_bar(window, sprites, player->squad[k], k);
            display_hp_xp(window, text, player->squad[k], k);
            display_item(window, sprites, player->squad[k], k);
        }
    }
}
