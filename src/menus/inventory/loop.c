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
#include "inventory.h"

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
    sfVector2f delim = {pos.x - MEMBER_POS[nb].x, pos.y - MEMBER_POS[nb].y};

    if (delim.y <= 140 && delim.y >= 0)
        if (delim.x >= 0 && delim.x <= 540)
            return true;
    return false;
}

static bool manage_click_items(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    sfIntRect rect0 = get_rect(ITEM_SPRITE[0], 0);
    sfIntRect rect2 = get_rect(ITEM_SPRITE[0], 2);
    int id = 0;
    int prev = ITEM_SPRITE[selection[1]];

    for (int k = 0; k < INVENTORY_SIZE; k++) {
        id = ITEM_SPRITE[player->inventory[k]];
        if (player->inventory[k] != -1 && is_on_item(k, pos)) {
            sfSprite_setTextureRect(display->tab[prev].sprite, rect0);
            sfSprite_setTextureRect(display->tab[id].sprite, rect2);
            selection[1] = k;
            return true;
        }
    }
    return false;
}

static bool manage_click_members(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    if (selection[0] != -1 && player->squad[selection[0]] != NULL &&
        player->squad[selection[0]]->id != player->id) {
        if (is_in_hitbox(pos, REMOVE_MEMBER) == true &&
            confirmation(display, player, selection)) {
            destroy_entities(player->squad[selection[0]]);
            player->squad[selection[0]] = NULL;
            selection[0] = -1;
        }
    }
    for (int k = 0; k < NB_ENTITY_SQUAD; k++)
        if (player->squad[k] != NULL && is_on_member(k, pos))
            if (drag_n_drop_member(display, player, selection, k) == -1)
                selection[0] = k;
    return true;
}

static bool manage_item(display_t *display, entity_t *player,
    int *selection, sfVector2i pos)
{
    if (ITEM_USE[player->inventory[selection[1]]] == ACTIVE)
        if (is_in_hitbox(pos, USE_BUTTON) == true &&
            confirmation(display, player, selection) == true) {
            player->inventory[selection[1]] = -1;
            selection[1] = -1;
        }
    if (is_in_hitbox(pos, REM_BUTTON) == true) {
        if (confirmation(display, player, selection) == true) {
            player->inventory[selection[1]] = -1;
            selection[1] = -1;
        }
    }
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
    if (selection[1] != -1)
        manage_item(display, player, selection, pos);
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

static void manage_item_hover(display_t *display, entity_t *player, int nb,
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
    manage_button_hover(display, USE_BUTTON, pos);
    manage_button_hover(display, REM_BUTTON, pos);
    manage_button_hover(display, REMOVE_MEMBER ,pos);
    for (int k = 0; k < INVENTORY_SIZE; k++)
        if (player->inventory[k] != -1 && selection[1] != k)
            manage_item_hover(display, player, k, pos);
}

static bool manage_keyboard_click(display_t *display, entity_t *player,
    int *selection)
{
    if (sfKeyboard_isKeyPressed(sfKeyTab))
        return false;
    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        return false;
    return true;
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
        if (event.type == sfEvtKeyPressed)
            menu = manage_keyboard_click(display, player, selection);
        if (menu == false)
            return false;
    }
    return menu;
}

void inventory(display_t *display, entity_t *player)
{
    bool menu = true;
    int selection[2] = {-1, -1};
    sfFont *font = sfFont_createFromFile(FONT);
    sfText *text = init_text(font, (sfVector2f){0, 0}, sfBlack, 25);

    player->inventory[0] = 1;
    player->inventory[1] = 11;
    while (sfRenderWindow_isOpen(display->window) && menu == true) {
        display_inventory(display, player, text, selection);
        sfRenderWindow_display(display->window);
        menu = manage_menu_events(display, player, selection);
    }
    player->inventory[0] = -1;
    player->inventory[1] = -1;
    sfText_destroy(text);
    sfFont_destroy(font);
}
