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

static void display_items(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player)
{
    int id = 0;
    int tab_id = 0;
    sfVector2f pos = {0, 260};

    for (int k = 0; k < INVENTORY_SIZE; k++) {
        id = player->inventory[k];
        if (id != -1) {
            pos.x = 643 + (k * 119);
            tab_id = ITEM_SPRITE[id];
            sfSprite_setPosition(sprites[tab_id].sprite, pos);
            sfRenderWindow_drawSprite(window, sprites[tab_id].sprite, NULL);
        }
    }
}

static void display_health_bar(sfRenderWindow *window, sprite_t *sprites,
    entity_t *member, int nb)
{
    double act_hp = member->stats->HP + member->mod->HP;
    sfVector2f ratio = {(act_hp / member->stats->HP) / 1.2, 1 / 1.2};
    sfVector2f pos = MEMBER_POS[nb];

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

static void display_hp_xp(sfRenderWindow *window, sfText *text,
    entity_t *member, int nb)
{
    int max_hp = member->stats->HP;
    int act_hp = max_hp + member->mod->HP;
    sfVector2f pos = (sfVector2f){MEMBER_POS[nb].x + LVL_OFST.x,
        MEMBER_POS[nb].y + LVL_OFST.y};
    char str[256];

    sfText_setCharacterSize(text, STATS_SIZE);
    sprintf(str, "LVL : %i", member->level);
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(window, text, NULL);
    sfText_setCharacterSize(text, STATS_LITTLE_SIZE);
    pos = (sfVector2f){MEMBER_POS[nb].x + HP_OFST.x,
        MEMBER_POS[nb].y + HP_OFST.y};
    sprintf(str, "HP : %i / %i", act_hp, max_hp);
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(window, text, NULL);
    pos = (sfVector2f){MEMBER_POS[nb].x + XP_OFST.x,
        MEMBER_POS[nb].y + XP_OFST.y};
    sprintf(str, "XP : %i / %i", member->xp,
        (XP_TO_LVL_UP * (int)pow(RATIO_XP_LVL_UP, member->level + 1)));
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(window, text, NULL);
}

static void display_stat(display_t *display, char *str, sfText *text,
    sfVector2f pos)
{
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_squad(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, sfText *text)
{
    sfVector2f pos = {10, 0};

    for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (player->squad[k] != NULL) {
            sfText_setString(text, player->squad[k]->name);
            sfText_setCharacterSize(text, NAME_SIZE);
            pos = MEMBER_POS[k];
            pos = (sfVector2f){pos.x + NAME_OFST.x, pos.y + NAME_OFST.y};
            sfText_setPosition(text, pos);
            sfRenderWindow_drawText(window, text, NULL);
            display_health_bar(window, sprites, player->squad[k], k);
            display_xp_bar(window, sprites, player->squad[k], k);
            display_hp_xp(window, text, player->squad[k], k);
        }
    }
}

static void display_member_details(display_t *display, entity_t *member,
    sfText *text, int player_id)
{
    int max_hp = member->stats->HP;
    int act_hp = max_hp + member->mod->HP;
    char str[256];

    sfText_setCharacterSize(text, STATS_SIZE);
    sprintf(str, "Health : %i / %i", act_hp, max_hp);
    display_stat(display, str, text, HP_POS);
    sprintf(str, "Attack : %i", member->stats->ATK);
    display_stat(display, str, text, ATK_POS);
    sprintf(str, "Speed : %i", member->stats->SPD);
    display_stat(display, str, text, SPD_POS);
    sprintf(str, "Precision : %i", member->stats->PRE);
    display_stat(display, str, text, PREC_POS);
    sprintf(str, "Crit chance : %i", member->stats->CRT);
    display_stat(display, str, text, CRIT_POS);
    sprintf(str, "Protection : %i", member->stats->PRO);
    display_stat(display, str, text, PROT_POS);
    if (member->id != player_id)
        sfRenderWindow_drawSprite(display->window,
            display->tab[REMOVE_MEMBER].sprite, NULL);
}

static void display_item_stats(display_t *display, int id, sfText *text)
{
    char str[256];

    sfText_setCharacterSize(text, STATS_SIZE);
    sprintf(str, "Health : %i", ITEM_STATS[id].HP);
    display_stat(display, str, text, ITEM_HP_POS);
    sprintf(str, "Attack : %i", ITEM_STATS[id].ATK);
    display_stat(display, str, text, ITEM_ATK_POS);
    sprintf(str, "Speed : %i", ITEM_STATS[id].SPD);
    display_stat(display, str, text, ITEM_SPD_POS);
    sprintf(str, "Precision : %i", ITEM_STATS[id].PRE);
    display_stat(display, str, text, ITEM_PREC_POS);
    sprintf(str, "Crit chance : %i", ITEM_STATS[id].CRT);
    display_stat(display, str, text, ITEM_CRIT_POS);
    sprintf(str, "Protection : %i", ITEM_STATS[id].PRO);
    display_stat(display, str, text, ITEM_PROT_POS);
}

static void display_item_details(display_t *display, int id, sfText *text)
{
    sfText_setString(text, ITEM_NAME[id]);
    sfText_setCharacterSize(text, NAME_SIZE);
    sfText_setPosition(text, NAME_POS);
    sfRenderWindow_drawText(display->window, text, NULL);
    sfText_setString(text, ITEM_DESCRIPTION[id]);
    sfText_setCharacterSize(text, DESC_SIZE);
    sfText_setPosition(text, DESCRIPTION_POS);
    sfRenderWindow_drawText(display->window, text, NULL);
    display_item_stats(display, id, text);
    if (ITEM_USE[id] == ACTIVE)
        sfRenderWindow_drawSprite(display->window,
            display->tab[USE_BUTTON].sprite, NULL);
    sfRenderWindow_drawSprite(display->window,
        display->tab[REM_BUTTON].sprite, NULL);
}

static void display_selection(display_t *display, entity_t *player,
    sfText *text, int *selection)
{
    if (selection[0] != -1 && player->squad[selection[0]] != NULL)
        display_member_details(display, player->squad[selection[0]], text,
            player->id);
    if (selection[1] != -1)
        display_item_details(display, player->inventory[selection[1]], text);
}

void display_inventory(display_t *display, entity_t *player, sfText *text,
    int *selection)
{
    sfRenderWindow_clear(display->window, sfBlack);
    sfRenderWindow_drawSprite(display->window,
        display->tab[INVENTORY].sprite, NULL);
    display_items(display->window, display->tab, player);
    display_squad(display->window, display->tab, player, text);
    display_selection(display, player, text, selection);
    sfRenderWindow_drawSprite(display->window,
        display->tab[CROSS].sprite, NULL);
}
