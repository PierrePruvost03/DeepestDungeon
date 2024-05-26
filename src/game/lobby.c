/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include <stdbool.h>

#include "tuto.h"
#include "menus.h"
#include "game.h"
#include "entity.h"
#include "my.h"

static void display_menu(sfRenderWindow *window, sprite_t *sprites)
{
    sfRenderWindow_clear(window, BG_DEFAULT_COLOR);
    sfRenderWindow_drawSprite(window, sprites[LOBBY_BCKG].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[START_GAME].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[QUIT_GAME].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[LOAD_SAVE].sprite, NULL);
    sfRenderWindow_display(window);
}

sfIntRect get_rect_menu(int index, int offset)
{
    sfIntRect rect;

    rect.left = MENU_IMG_RESIZE[index].x * offset;
    rect.top = 0;
    rect.width = MENU_IMG_RESIZE[index].x;
    rect.height = MENU_IMG_RESIZE[index].y;
    return rect;
}

int is_in_hitbox_menu(sfVector2i pos, int index)
{
    int resx = pos.x - MENU_IMG_POSITION[index].x;
    int resy = pos.y - MENU_IMG_POSITION[index].y;

    if (resx < MENU_IMG_RESIZE[index].x && resx > 0)
        if (resy < MENU_IMG_RESIZE[index].y && resy > 0)
            return true;
    return false;
}

static int destroy_player(entity_t *player)
{
    free(player);
}

static int launch_game(display_t *display)
{
    int hero = 0;
    entity_t *player = {0};

    tuto_loop(display);
    hero = hero_selection(display);
    if (hero == -1)
        return false;
    player = setting_entity_from_file(hero);
    logs(SUCCESS, "Game entities launched");
    game(display, player);
    destroy_player(player);
    return true;
}

static int manage_menu_click(display_t *display, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);

    if (is_in_hitbox_menu(pos, QUIT_GAME) == true)
        return false;
    if (is_in_hitbox_menu(pos, START_GAME) == true)
        return launch_game(display);
    if (is_in_hitbox_menu(pos, LOAD_SAVE) == true)
        return set_save_from_file(display);
    return true;
}

static void manage_button_hover(sfRenderWindow *window, sprite_t *sprites,
    int k, int *hover)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);    
    sfIntRect rect;

    if (is_in_hitbox_menu(pos, k) == true) {
        hover[0] = hover[1];
        hover[1] = IN;
        rect = get_rect_menu(k, 1);
        sfSprite_setTextureRect(sprites[k].sprite, rect);
    } else {
        hover[0] = hover[1];
        hover[1] = OUT;
        rect = get_rect_menu(k, 0);
        sfSprite_setTextureRect(sprites[k].sprite, rect);
    }
}

static void manage_options_hover(sfRenderWindow *window, sprite_t *sprites,
    int *hover)
{
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);

    manage_button_hover(window, sprites, START_GAME, hover);
    manage_button_hover(window, sprites, QUIT_GAME, hover);
    manage_button_hover(window, sprites, LOAD_SAVE, hover);
}

static void manage_sound_hover(display_t *display, int *hover)
{
    if (hover[0] == OUT && hover[1] == IN)
        play_sound(display->sounds[WRONG_WAV]);
    else
        sfMusic_pause(display->sounds[WRONG_WAV]);
}

static int manage_menu_events(display_t *display, sprite_t *sprites, int *hover)
{
    sfEvent event;
    int menu = true;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        manage_options_hover(display->window, sprites, hover);
        manage_sound_hover(display, hover);
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
        if (event.type == sfEvtMouseButtonPressed)
            menu = manage_menu_click(display, sprites);
        if (menu == false)
            return menu;
    }
    return menu;
}

int lobby_loop(display_t *display)
{
    int menu = true;
    sprite_t *sprites = init_menu_sprites();
    int hover[2] = {OUT, OUT};

    while (sfRenderWindow_isOpen(display->window) && menu == true) {
        display_menu(display->window, sprites);
        menu = manage_menu_events(display, sprites, hover);
    }
    destroy_sprites(sprites, NB_MENU_IMG);
    return 0;
}
