/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** display/display_game.c
*/

#include "game.h"
#include "entity.h"

#include <stdio.h>

void get_sprite_map(dungeon_t *dungeon, entity_t *player)
{
    char **map = ACTUAL_MAP.char_map;
    int i = 0;

    dungeon->display = malloc(sizeof(sprite_t) *
        (SIZE_MAP * SIZE_MAP));
    for (int y = 0; map[y] != NULL; ++y) {
        for (int x = 0; map[y][x] != '\0'; ++x) {
            dungeon->display[i] = draw_square(dungeon, map, x, y);
            i += 1;
        }
    }
    move_sprites_map(dungeon->display, (MAP_VISIBLE_X / 2) / MAP_SQUARE
        - player->pos[0], (MAP_VISIBLE_Y / 2) / MAP_SQUARE - player->pos[1]);
}

static void set_pos_up_down(char **map, entity_t *player, int pos)
{
    int y = 1;

    if (pos == DOWN)
        y = 18;
    for (size_t x = 1; x < 19; x++) {
        if (map[y + 1][x] == MAP_DOOR || map[y - 1][x] == MAP_DOOR) {
            player->pos[0] = x;
            player->pos[1] = y;
            return;
        }
    }
}

static void set_pos_side(char **map, entity_t *player, int pos)
{
    int x = 1;

    if (pos == RIGHT)
        x = 18;
    for (size_t y = 1; y < 19; y++) {
        if (map[y][x + 1] == MAP_DOOR || map[y][x - 1] == MAP_DOOR) {
            player->pos[0] = x;
            player->pos[1] = y;
            return;
        }
    }
}

static void change_coordinates(dungeon_t *dungeon, entity_t *player)
{
    switch (player->movement) {
        case LEFT:
            dungeon->co_map.x -= 1;
            set_pos_side(ACTUAL_MAP.char_map, player, RIGHT);
            break;
        case RIGHT:
            dungeon->co_map.x += 1;
            set_pos_side(ACTUAL_MAP.char_map, player, LEFT);
            break;
        case UP:
            dungeon->co_map.y -= 1;
            set_pos_up_down(ACTUAL_MAP.char_map, player, DOWN);
            break;
        case DOWN:
            dungeon->co_map.y += 1;
            set_pos_up_down(ACTUAL_MAP.char_map, player, UP);
            break;
    }
}

static void destroy_map_display(sprite_t *map)
{
    for (int i = 0; i < SIZE_MAP * SIZE_MAP; ++i) {
        sfSprite_destroy(map[i].sprite);
        sfTexture_destroy(map[i].texture);
    }
}

void change_map(dungeon_t *dungeon, entity_t *player)
{
    if (ACTUAL_MAP.char_map[player->pos[1]]
        [player->pos[0]] == MAP_DOOR) {
        if (dungeon->display != NULL) {
            destroy_map_display(dungeon->display);
        }
        change_coordinates(dungeon, player);
        get_sprite_map(dungeon, player);
        set_pnj_in_map(&ACTUAL_MAP, dungeon->pnjs);
    }
}

void display_map(sprite_t *map, display_t *display)
{
    for (int i = 0; i < SIZE_MAP * SIZE_MAP; ++i) {
        sfRenderWindow_drawSprite(display->window, map[i].sprite, NULL);
    }
}

void main_display(dungeon_t *dungeon, entity_t *player, display_t *display)
{
    change_map(dungeon, player);
    display_map(dungeon->display, display);
    player->rect = display_entity(display->window, player->clock,
        player->display[EXPLO_STATE], player->rect);
    sfRenderWindow_display(display->window);
    sfRenderWindow_clear(display->window, BG_DEFAULT_COLOR);
}
