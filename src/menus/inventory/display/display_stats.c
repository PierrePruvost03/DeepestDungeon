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

static void display_hp(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    char str[256];

    sprintf(str, "%i", stats.HP);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_HEART_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_protection(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    char str[256];

    sprintf(str, "%i", stats.PRO);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_PROTECTION_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_speed(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    char str[256];

    sprintf(str, "%i", stats.SPD);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_SPEED_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_attack(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    char str[256];

    sprintf(str, "%i", stats.ATK);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_ATTACK_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_crit(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    char str[256];

    sprintf(str, "%i", stats.CRT);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_CRITICAL_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

static void display_precision(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    char str[256];
    sfVector2f combined = combine_vectors(pos, STAT_PRECISION_OFST);

    sprintf(str, "%i", stats.PRE);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_PRECISION_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

static int *get_item_stats(int *items, int *stats)
{
    for (int k = 0; k < NB_ITEMS_MEMBER; k++) {
        if (items[k] != EMPTY) {
            stats[0] += ITEM_STATS[items[k]].HP;
            stats[1] += ITEM_STATS[items[k]].ATK;
            stats[2] += ITEM_STATS[items[k]].CRT;
            stats[3] += ITEM_STATS[items[k]].PRE;
            stats[4] += ITEM_STATS[items[k]].PRO;
            stats[5] += ITEM_STATS[items[k]].SPD;
        }
    }
    return stats;
}

static void display_stat(display_t *display, sfText *text, int member_stat,
    int items_stat)
{
    sfVector2f pos = sfText_getPosition(text);
    int text_size = 0;
    char str[256];

    sprintf(str, "%d", member_stat);
    sfText_setString(text, str);
    text_size = (int)sfText_getLocalBounds(text).width;
    pos.x += text_size + 10;
    if (items_stat > 0) {
        sfText_setColor(text, sfGreen);
        sfSprite_setPosition(display->tab[STAT_UP_ARROW].sprite, pos);
        sfRenderWindow_drawSprite(display->window, display->tab[STAT_UP_ARROW].sprite, NULL);
    }
    else if (items_stat < 0) {
        sfText_setColor(text, sfRed);
        sfSprite_setPosition(display->tab[STAT_DOWN_ARROW].sprite, pos);
        sfRenderWindow_drawSprite(display->window, display->tab[STAT_DOWN_ARROW].sprite, NULL);
    }
}

static void display_stat_sprite(display_t *display, sfVector2f combined, int index)
{
    combined.x -= 45;
    sfSprite_setPosition(display->tab[index].sprite, combined);
    sfRenderWindow_drawSprite(display->window,
        display->tab[index].sprite, NULL);
}

void display_member_stats(display_t *display, sfText *text, stats_t stats,
    int *items)
{
    int cast_stats[6] = {stats.HP, stats.ATK, stats.CRT, stats.PRE,
        stats.PRO, stats.SPD};
    int items_stat[6] = {0};
    sfVector2f pos = STATS_POS[MEMBER_STATS_POS];
    sfVector2f combined = {0};

    get_item_stats(items, items_stat);
    sfText_setCharacterSize(text, STATS_SIZE);
    for (int k = 0; k < NB_STATS; k++) {
        combined = combine_vectors(pos, STAT_OFST[k]);
        sfText_setPosition(text, combined);
        display_stat(display, text, cast_stats[k], items_stat[k]);
        display_stat_sprite(display, combined, STAT_SPR_INDEX[k]);
        sfRenderWindow_drawText(display->window, text, NULL);
        sfText_setColor(text, sfWhite);
    }
}
/*
    sfText_setCharacterSize(text, STATS_SIZE);
    display_hp(display, text, stats, pos);
    display_protection(display, text, stats, pos);
    display_speed(display, text, stats, pos);
    display_attack(display, text, stats, pos);
    display_crit(display, text, stats, pos);
    display_precision(display, text, stats, pos);
}
*/