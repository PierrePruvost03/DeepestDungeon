/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>

#include "menus.h"
#include "game.h"
#include "entity.h"
#include "my.h"

static void display_menu(sfRenderWindow *window, sprite_t *sprites)
{
    sfRenderWindow_clear(window, BG_DEFAULT_COLOR);
    sfRenderWindow_drawSprite(window, sprites[IG_MENU_BCKG].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[BACK].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[OPTIONS].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[HELP].sprite, NULL);
    sfRenderWindow_display(window);
}

static int manage_menu_click(display_t *display, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);

    if (is_in_hitbox_menu(pos, BACK) == true)
        return false;
    if (is_in_hitbox_menu(pos, OPTIONS) == true);
    if (is_in_hitbox_menu(pos, HELP) == true)
        help_popup(display, sprites);
    return true;
}

static void manage_button_hover(sfRenderWindow *window, sprite_t *sprites,
    int k, sfVector2i pos)
{
    sfIntRect rect;

    if (is_in_hitbox_menu(pos, k) == 1) {
        rect = get_rect_menu(k, 1);
        sfSprite_setTextureRect(sprites[k].sprite, rect);
    } else {
        rect = get_rect_menu(k, 0);
        sfSprite_setTextureRect(sprites[k].sprite, rect);
    }
}

static void manage_options_hover(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);

    manage_button_hover(window, sprites, BACK, pos);
    manage_button_hover(window, sprites, OPTIONS, pos);
    manage_button_hover(window, sprites, HELP, pos);
}

static int manage_menu_events(display_t *display, sprite_t *sprites)
{
    sfEvent event;
    int menu = true;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        manage_options_hover(display->window, sprites);
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
        if (event.type == sfEvtKeyPressed &&
            sfKeyboard_isKeyPressed(sfKeyEscape) == true)
            return false;
        if (event.type == sfEvtMouseButtonPressed)
            menu = manage_menu_click(display, sprites);
        if (menu == false)
            return menu;
    }
    return menu;
}

void parameters(display_t *display)
{
    int menu = true;
    sprite_t *sprites = init_menu_sprites();

    while (sfRenderWindow_isOpen(display->window) && menu == true) {
        display_menu(display->window, sprites);
        menu = manage_menu_events(display, sprites);
    }
    destroy_sprites(sprites, NB_MENU_IMG);
}
