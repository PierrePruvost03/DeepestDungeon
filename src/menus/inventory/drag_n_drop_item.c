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

    sfRenderWindow_clear(window, sfBlack);
    display_inventory(display, player, text, selection);
    sfRenderWindow_drawSprite(window, sprites[HOVER_MEMBER].sprite, NULL);
    sfRenderWindow_drawSprite(window, sprites[ITEM_HINT].sprite, NULL);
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
    sfSprite_setPosition(display->tab[ITEM_HINT].sprite,
        (sfVector2f){pos.x, pos.y});
}

static int check_if_already_equipped(entity_t *player, int id)
{
    for (int k = 0; k < NB_ENTITY_SQUAD; k++)
        if (player->squad[k] != NULL && player->squad[k]->item == id)
            player->squad[k]->item = -1;
}

static int check_pos_action(entity_t *player, int id,
    sfVector2i pos)
{
    int dest = -1;

    for (int k = 0; k < NB_ENTITY_SQUAD; k++) {
        if (pos.x - MEMBER_POS[k].x >= 0 && pos.x - MEMBER_POS[k].x <= 460 &&
            pos.y - MEMBER_POS[k].y >= 0 && pos.y - MEMBER_POS[k].y <= 111) {
            dest = k;
            }
    }
    if (dest == -1)
        return 0;
    if (player->squad[2] == NULL)
        player->squad[2] = setting_entity_from_file(SAMURAI_COMMANDER);
    if (player->squad[dest] != NULL) {
        check_if_already_equipped(player, id);
        player->squad[dest]->item = id;
    }
    return 0;
}

static int unset_params(display_t *display, sfText *text, sfFont *font)
{
    sfSprite_setPosition(display->tab[HOVER_MEMBER].sprite,
        (sfVector2f){-1000, -1000});
    sfText_destroy(text);
    sfFont_destroy(font);
    sfSprite_setScale(display->tab[ITEM_HINT].sprite, (sfVector2f){1, 1});
}

int drag_n_drop_item(display_t *display, entity_t *player, int *selection,
    int id)
{
    sfFont *font = sfFont_createFromFile(FONT);
    sfText *text = init_text(font, (sfVector2f){0, 0}, sfBlack, 25);
    sfVector2i pos = sfMouse_getPosition((sfWindow *)display->window);
    int hover = -1;

    usleep(100000);
    sfSprite_setScale(display->tab[ITEM_HINT].sprite, (sfVector2f){2, 2});
    while (sfMouse_isButtonPressed(sfMouseLeft) &&
        sfRenderWindow_isOpen(display->window)) {
        pos = sfMouse_getPosition((sfWindow *)display->window);
        manage_events(display, pos, &hover);
        display_drag(display, player, selection, text);
        display_sugg(display, pos);
        sfRenderWindow_display(display->window);
    }
    unset_params(display, text, font);
    return check_pos_action(player, id, pos);
}
