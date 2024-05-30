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

    sprintf(str, "%i", stats.PRE);
    sfText_setString(text, str);
    sfText_setPosition(text, combine_vectors(pos, STAT_PRECISION_OFST));
    sfRenderWindow_drawText(display->window, text, NULL);
}

void display_stats(display_t *display, sfText *text, stats_t stats,
    sfVector2f pos)
{
    sfSprite_setPosition(display->tab[STATS_LOGO].sprite, pos);
    sfRenderWindow_drawSprite(display->window,
        display->tab[STATS_LOGO].sprite, NULL);
    sfText_setCharacterSize(text, STATS_SIZE);
    display_hp(display, text, stats, pos);
    display_protection(display, text, stats, pos);
    display_speed(display, text, stats, pos);
    display_attack(display, text, stats, pos);
    display_crit(display, text, stats, pos);
    display_precision(display, text, stats, pos);
}
