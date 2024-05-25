/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>

#include "my.h"
#include "game.h"
#include "menus.h"

static void display_menu(sfRenderWindow *window, sprite_t *sprites)
{
    sfRenderWindow_clear(window, BG_DEFAULT_COLOR);
    sfRenderWindow_drawSprite(window, sprites[HEROES_BCKG].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[SELECT].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[IDLE_FIRE_KNIGHT].sprite, NULL);
    sfRenderWindow_drawSprite(window,
        sprites[IDLE_WIZARD_WANDERER].sprite, NULL);
    sfRenderWindow_drawSprite(window,
        sprites[IDLE_NINJA_PEASANT].sprite, NULL);
    sfRenderWindow_display(window);
}

static bool is_in_hero(sfVector2i pos, int k)
{
    int resx = pos.x - (int)(SELECTOR_POS.x + SELECTOR_OFST.x * k);
    int resy = pos.y - (int)(SELECTOR_POS.y);

    if (resx <= SELECTOR_OFST.x && resx >= 0)
        if (resy <= HERO_HEIGHT && resy >= 0)
        return true;
    return false;
}

static int manage_menu_click(sfRenderWindow *window, sprite_t *sprites,
    sfVector2i pos)
{
    for (int k = 0; k < NB_HEROES; k++) {
        if (is_in_hero(pos, k) == true)
            return k;
    }
    return -1;
}

static void manage_options_hover(sfRenderWindow *window, sprite_t *sprites,
    sfVector2i pos)
{
    for (int k = 0; k < NB_HEROES; k++) {
        if (is_in_hero(pos, k) == true) {
            sfSprite_setPosition(sprites[SELECT].sprite,
                (sfVector2f){(640 * k) + 130, 880});
            return;
        }
    }
    sfSprite_setPosition(sprites[SELECT].sprite, (sfVector2f){-1000, -1000});
}

static int manage_menu_events(sfRenderWindow *window, sprite_t *sprites)
{
    sfEvent event;
    int res = -1;
    sfVector2i pos;

    while (sfRenderWindow_pollEvent(window, &event)) {
        pos = sfMouse_getPosition((sfWindow *)window);
        manage_options_hover(window, sprites, pos);
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            res = manage_menu_click(window, sprites, pos);
        if (res != -1)
            return res;
    }
    return res;
}

int hero_selection(display_t *display)
{
    sprite_t *sprites = init_menu_sprites();
    sfClock *clock;
    int res = -1;

    while (sfRenderWindow_isOpen(display->window) && res == -1) {
        res = manage_menu_events(display->window, sprites);
        display_menu(display->window, sprites);
    }
    destroy_sprites(sprites, NB_MENU_IMG);
    return res;
}
