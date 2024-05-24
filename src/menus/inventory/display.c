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

static void display_stat(display_t *display, char *str, sfText *text,
    sfVector2f pos)
{
    sfText_setString(text, str);
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_item_buffs(display_t *display, entity_t *member,
    sfText *text)
{
    char str[256];

    sfText_setColor(text, BUFF_COLOR);
    sfText_setPosition(text, BUFF_MSG);
    sprintf(str, "An item is buffing your stats !");
    sfText_setString(text, str);
    sfRenderWindow_drawText(display->window, text, NULL);
    sprintf(str, "+%i", ITEM_STATS[member->item].HP);
    display_stat(display, str, text, HP_BUFF_POS);
    sprintf(str, "+%i", ITEM_STATS[member->item].ATK);
    display_stat(display, str, text, ATK_BUFF_POS);
    sprintf(str, "+%i", ITEM_STATS[member->item].SPD);
    display_stat(display, str, text, SPD_BUFF_POS);
    sprintf(str, "+%i", ITEM_STATS[member->item].PRE);
    display_stat(display, str, text, PREC_BUFF_POS);
    sprintf(str, "+%i", ITEM_STATS[member->item].CRT);
    display_stat(display, str, text, CRIT_BUFF_POS);
    sprintf(str, "+%i", ITEM_STATS[member->item].PRO);
    display_stat(display, str, text, PROT_BUFF_POS);
    sfText_setColor(text, sfBlack);
}

static void display_member_details(display_t *display, entity_t *member,
    sfText *text)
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
    if (member->item != -1)
        display_item_buffs(display, member, text);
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
    sfRenderWindow_drawSprite(display->window,
        display->tab[REM_BUTTON].sprite, NULL);
}

static void display_selection(display_t *display, entity_t *player,
    sfText *text, int *selection)
{
    if (selection[0] != -1 && player->squad[selection[0]] != NULL) {
        display_member_details(display, player->squad[selection[0]], text);
        if (player->squad[selection[0]]->id != player->id)
            sfRenderWindow_drawSprite(display->window,
                display->tab[REMOVE_MEMBER].sprite, NULL);
    }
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
