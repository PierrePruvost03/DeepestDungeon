/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>

#include "my.h"
#include "game.h"

static void display_squad(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player)
{
}

static void display_menu(sfRenderWindow *window, sprite_t *sprites)
{
    sfRenderWindow_clear(window, sfBlack);
    sfRenderWindow_drawSprite(window, sprites[TEST_BACKGROUND].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[COVER].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[TEST_MENU].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[CROSS].sprite, NULL);
    sfRenderWindow_display(window);
}

static int is_in_hitbox(sfVector2i pos, int index)
{
    int resx = pos.x - POSITION[index].x;
    int resy = pos.y - POSITION[index].y;

    if (resx < RESIZE[index].x && resx > 0)
        if (resy < RESIZE[index].y && resy > 0)
            return true;
    return false;
}

static int manage_menu_click(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);

    if (is_in_hitbox(pos, TEST_MENU) == false)
        return false;
    if (is_in_hitbox(pos, CROSS) == true)
        return false;
    return true;
}

static void manage_button_hover(sfRenderWindow *window, sprite_t *sprites,
    int k)
{
    sfIntRect rect;
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);

    if (is_in_hitbox(pos, k) == 1) {
        rect = get_rect(k, 1);
        sfSprite_setTextureRect(sprites[k].sprite, rect);
    } else {
        rect = get_rect(k, 0);
        sfSprite_setTextureRect(sprites[k].sprite, rect);
    }
}

static void manage_options_hover(sfRenderWindow *window, sprite_t *sprites)
{
    //manage_button_hover(window, sprites, CROSS);
}

static int manage_menu_events(sfRenderWindow *window, sprite_t *sprites)
{
    sfEvent event;
    int menu = true;

    while (sfRenderWindow_pollEvent(window, &event)) {
        manage_options_hover(window, sprites);
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            menu = manage_menu_click(window, sprites);
    }
    return menu;
}

void inventory(display_t *display, entity_t *player)
{
    int menu = true;
    sfFont *font = sfFont_createFromFile(FONT);
    sfText *text = init_text(font);
    //sfIntRect rect = get_rect(BOUTON_MENU, 2);
    //sfSprite_setTextureRect(sprites[BOUTON_MENU].sprite, rect);
    while (sfRenderWindow_isOpen(display->window) && menu == true) {
        display_menu(display->window, display->tab);
        menu = manage_menu_events(display->window, display->tab);
    }
    //rect = get_rect(BOUTON_MENU, 0);
    //sfSprite_setTextureRect(sprites[BOUTON_MENU].sprite, rect);
}
