/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include "entity.h"
#include "game.h"
#include "sprites.h"

static void display_popup(display_t *display, entity_t *player, sfText *text)
{
    sfRenderWindow *window = display->window;
    sprite_t *sprites = display->tab;

    sfRenderWindow_clear(window, sfBlack);
    sfRenderWindow_drawSprite(window, sprites[BACKGROUND].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[COVER].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[UP_POPUP].sprite, NULL);
    sfRenderWindow_drawText(window, text, NULL);
    for (int k = BUT_ATTACK; k <= BUT_CRITIC; k++)
        sfRenderWindow_drawSprite(window, sprites[k].sprite, NULL);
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

static int find_click(sfVector2i pos, sprite_t *sprites)
{
    sfIntRect rect;

    if (is_in_hitbox(pos, BUT_ATTACK) == 1)
        return ATK;
    if (is_in_hitbox(pos, BUT_HEALTH) == 1)
        return HP;
    if (is_in_hitbox(pos, BUT_SPEED) == 1)
        return SPD;
    if (is_in_hitbox(pos, BUT_PRECISION) == 1)
        return PRE;
    if (is_in_hitbox(pos, BUT_CRITIC) == 1)
        return CRT;
    return -1;
}

static void manage_popup_click(sfRenderWindow *window, sprite_t *sprites,
    int *run)
{
    sfIntRect rect;
    sfVector2i pos = sfMouse_getPosition((sfWindow *)window);

    *run = find_click(pos, sprites);
}

static char *manage_popup_events(display_t *display, int *run)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        manage_button_hover(display->window, display->tab, BUT_ATTACK);
        manage_button_hover(display->window, display->tab, BUT_HEALTH);
        manage_button_hover(display->window, display->tab, BUT_SPEED);
        manage_button_hover(display->window, display->tab, BUT_PRECISION);
        manage_button_hover(display->window, display->tab, BUT_CRITIC);
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_popup_click(display->window, display->tab, run);
    }
}

int chose_stat(display_t *display, entity_t *player, char *member_name)
{
    int res = -1;
    sfFont *font = sfFont_createFromFile(FONT);
    sfText *text = init_text(font, (sfVector2f){900, 425}, sfBlack, 25);

    sfText_setString(text, member_name);
    while (res == -1 && sfRenderWindow_isOpen(display->window)) {
        manage_popup_events(display, &res);
        display_popup(display, player, text);
        sfRenderWindow_display(display->window);
    }
    sfText_destroy(text);
    sfFont_destroy(font);
    return res;
}
