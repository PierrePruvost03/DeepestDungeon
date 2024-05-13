/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "combat.h"

static maps_t *get_actual_map(dungeon_t *dungeon)
{
    maps_t *looking = NULL;

    for (int k = 0; k < NB_MAPS; k++) {
        looking = dungeon->maps[k];
        if (dungeon->id_actuall_map == looking->id)
            return looking;
    }
    return NULL;
}

static void move_rect_sprite(entity_t *entity)
{
    if (entity == NULL)
        return;
    if (entity->rect.left + 32 > 96)
        entity->rect.left = 0;
    else
        entity->rect.left += 32;
    sfSprite_setTextureRect(entity->display[EXPLO_STATE]->sprite,
        entity->rect);
}

static void movement_key(maps_t *map, entity_t *player, int pos_x, int pos_y)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        if (player->pos[1] > 0 && map->map[pos_y - 1][pos_x] != 'X')
            player->pos[1] -= 1;
        move_rect_sprite(player);
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        if (player->pos[1] < 19 && map->map[pos_y + 1][pos_x] != 'X')
            player->pos[1] += 1;
        move_rect_sprite(player);
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ)) {
        if (player->pos[0] > 0 && map->map[pos_y][pos_x - 1] != 'X')
            player->pos[0] -= 1;
        move_rect_sprite(player);
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        if (player->pos[0] < 19 && map->map[pos_y][pos_x + 1] != 'X')
            player->pos[0] += 1;
        move_rect_sprite(player);
    }
}

static void manage_keyboard_click(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    maps_t *map = get_actual_map(dungeon);
    int pos_x = player->pos[0];
    int pos_y = player->pos[1];

    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        parameters(window, sprites);
    movement_key(map, player, pos_x, pos_y);
    //Set visible screenz
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    if (is_combat_start(dungeon, player) == sfTrue)
        combat_loop(window, player);
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void manage_mouse_click(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
}

void event_listener(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(window, sprites);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(window, sprites, player, dungeon);
    }
}
