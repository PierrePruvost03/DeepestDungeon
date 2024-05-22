/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>
#include <stdio.h>

#include "my.h"
#include "game.h"
#include "entity.h"
#include "items.h"

static bool is_on_item(int nb, sfVector2i pos)
{
    int delim_x = pos.x - (643 + (119 * nb));

    if (delim_x <= 100 && delim_x >= 0)
        if (pos.y - 260 >= 0 && pos.y - 260 <= 100)
            return true;
    return false;
}

static bool is_on_member(int nb, sfVector2i pos)
{
    int delim_y = pos.y - (160 + (140 * nb));

    if (delim_y <= 140 && delim_y >= 0)
        if (pos.x >= 0 && pos.x <= 540)
            return true;
    return false;
}

static bool manage_click_items(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    sfIntRect rect0 = get_rect(ITEM_SPRITE[0], 0);
    sfIntRect rect2 = get_rect(ITEM_SPRITE[0], 2);
    int id = 0;

    for (int k = 0; k < INVENTORY_SIZE && player->inventory[k] != -1; k++) {
        id = ITEM_SPRITE[player->inventory[k]];
        if (is_on_item(k, pos)) {
            sfSprite_setTextureRect(display->tab[id].sprite, rect2);
            selection[1] = k;
            return true;
        } else {
            sfSprite_setTextureRect(display->tab[id].sprite, rect0);
            selection[1] = -1;
        }
    }
    return false;
}

static bool manage_click_members(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    for (int k = 0; k < NB_ENTITY_SQUAD && player->squad[k] != NULL; k++)
            if (is_on_member(k, pos))
                selection[0] = k;
    return true;
}

static bool manage_menu_click(display_t *display, entity_t *player,
    int *selection)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);

    if (is_in_hitbox(pos, INVENTORY) == false)
        return false;
    if (is_in_hitbox(pos, CROSS) == true)
        return false;
    manage_click_items(display, player, selection, pos);
    manage_click_members(display, player, selection, pos);
    return true;
}

static void manage_button_hover(display_t *display, int k, sfVector2i pos)
{
    sfIntRect rect;

    if (is_in_hitbox(pos, k) == 1) {
        rect = get_rect(k, 1);
        sfSprite_setTextureRect(display->tab[k].sprite, rect);
    } else {
        rect = get_rect(k, 0);
        sfSprite_setTextureRect(display->tab[k].sprite, rect);
    }
}

static void manage_item_hover(display_t * display, entity_t *player, int nb,
    sfVector2i pos)
{
    int id = ITEM_SPRITE[player->inventory[nb]];
    sfIntRect rect;

    if (is_on_item(nb, pos) == true) {
        rect = get_rect(id, 1);
        sfSprite_setTextureRect(display->tab[id].sprite, rect);
    } else {
        rect = get_rect(id, 0);
        sfSprite_setTextureRect(display->tab[id].sprite, rect);
    }
}

static void manage_options_hover(display_t *display, entity_t *player,
    int *selection)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);

    manage_button_hover(display, CROSS, pos);
    for (int k = 0; k < INVENTORY_SIZE; k++)
        if (player->inventory[k] != -1 && selection[1] != k)
            manage_item_hover(display, player, k, pos);
}

static int manage_menu_events(display_t *display, entity_t *player,
    int *selection)
{
    sfEvent event;
    int menu = true;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(display->window);
            return false;
        }
        manage_options_hover(display, player, selection);
        if (event.type == sfEvtMouseButtonPressed)
            menu = manage_menu_click(display, player, selection);
        if (event.type == sfEvtKeyPressed &&
        sfKeyboard_isKeyPressed(sfKeyEscape))
            return false;
    }
    return menu;
}

static void fake_init(entity_t *player)
{
    player->inventory[0] = 0;
    player->inventory[1] = 1;
    player->inventory[2] = 2;
    player->inventory[3] = 3;
    player->squad[1] = malloc(sizeof(entity_t));
    player->squad[2] = malloc(sizeof(entity_t));
    player->squad[3] = malloc(sizeof(entity_t));

    player->squad[1]->stats = malloc(sizeof(stats_t));
    player->squad[1]->mod = malloc(sizeof(stats_t));

    player->squad[2]->stats = malloc(sizeof(stats_t));
    player->squad[2]->mod = malloc(sizeof(stats_t));

    player->squad[3]->stats = malloc(sizeof(stats_t));
    player->squad[3]->mod = malloc(sizeof(stats_t));

    player->squad[1]->name = "Ilias";
    player->squad[1]->stats->HP = 100;
    player->squad[1]->mod->HP = -42;
    player->squad[2]->name = "Thomas";
    player->squad[2]->stats->HP = 100;
    player->squad[2]->mod->HP = -99;
    player->squad[3]->name = "Edouard";
    player->squad[3]->stats->HP = 84;
    player->squad[3]->mod->HP = -42;
}

void inventory(display_t *display, entity_t *player)
{
    bool menu = true;
    int selection[2] = {-1, -1};
    sfFont *font = sfFont_createFromFile(FONT);
    sfText *text = init_text(font, (sfVector2f){0, 0}, sfBlack, 25);

    fake_init(player);
    while (sfRenderWindow_isOpen(display->window) && menu == true) {
        display_inventory(display, player, text, selection);
        menu = manage_menu_events(display, player, selection);
    }
    sfText_destroy(text);
    sfFont_destroy(font);
}
