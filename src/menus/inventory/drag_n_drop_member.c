/*
** EPITECH PROJECT, 2024
** event_menu_file.c
** File description:
** managing event
*/

#include "entity.h"
#include "game.h"
#include "sprites.h"
#include "inventory.h"

static void display_drag(display_t *display, entity_t *player, int *selection,
    sfText *text)
{
    sfRenderWindow *window = display->window;
    sprite_t *sprites = display->tab;

    sfRenderWindow_clear(window, BG_DEFAULT_COLOR);
    display_inventory(display, player, text, selection);
    sfRenderWindow_drawSprite(window, sprites[HOVER_MEMBER].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[MEMBER_DRAG].sprite, NULL);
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

static void manage_hover(display_t *display, sfVector2i pos,
    int *hover)
{
    for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (pos.x - MEMBER_POS[k].x >= 0 && pos.x - MEMBER_POS[k].x <= 460 &&
            pos.y - MEMBER_POS[k].y >= 0 && pos.y - MEMBER_POS[k].y <= 111) {
            sfSprite_setPosition(display->tab[HOVER_MEMBER].sprite,
                MEMBER_POS[k]);
            sfSprite_setColor(display->tab[HOVER_MEMBER].sprite,
                sfWhite);
            return;
        }
    }
    sfSprite_setColor(display->tab[HOVER_MEMBER].sprite, sfTransparent);
}

static char *manage_events(display_t *display, sfVector2i pos,
    int *hover)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        manage_hover(display, pos, hover);
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
    }
}

static void display_sugg(display_t *display, sfVector2i pos)
{
    sfSprite_setPosition(display->tab[MEMBER_DRAG].sprite,
        (sfVector2f){pos.x, pos.y});
}

static int check_pos_action(entity_t *player, int index_click,
    sfVector2i pos, int *selection)
{
    int to_swap = -1;

    for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (pos.x - MEMBER_POS[k].x >= 0 && pos.x - MEMBER_POS[k].x <= 460 &&
            pos.y - MEMBER_POS[k].y >= 0 && pos.y - MEMBER_POS[k].y <= 111) {
            to_swap = k;
        }
    }
    if (to_swap == -1 || to_swap == index_click)
        return 0;
    swap_entity(player, index_click, to_swap);
    if (selection[0] == index_click)
        selection[0] = to_swap;
    else if (selection[0] == to_swap)
        selection[0] = index_click;
    return 0;
}

int drag_n_drop_member(display_t *display, entity_t *player, int *selection,
    int index_click)
{
    sfFont *font = sfFont_createFromFile(FONT);
    sfText *text = init_text(font, (sfVector2f){0, 0}, sfBlack, 25);
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);
    int hover = -1;

    usleep(100000);
    while (sfMouse_isButtonPressed(sfMouseLeft) &&
        sfRenderWindow_isOpen(display->window)) {
        pos = sfMouse_getPosition((sfWindow *)display->window);
        manage_events(display, pos, &hover);
        display_drag(display, player, selection, text);
        display_sugg(display, pos);
        sfRenderWindow_display(display->window);
    }
    sfSprite_setPosition(display->tab[HOVER_MEMBER].sprite,
        (sfVector2f){-1000, -1000});
    sfText_destroy(text);
    sfFont_destroy(font);
    return check_pos_action(player, index_click, pos, selection);
}
