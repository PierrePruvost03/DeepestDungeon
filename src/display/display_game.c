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

    dungeon->display = malloc(sizeof(sprite_t));
    dungeon->display->texture = sfTexture_create(MAP_VISIBLE_X * 2,
        MAP_VISIBLE_Y * 2);
    for (int y = 0; map[y] != NULL; ++y) {
        for (int x = 0; map[y][x] != '\0'; ++x) {
            draw_square(dungeon, map, x, y);
        }
    }
    dungeon->display->sprite = sfSprite_create();
    dungeon->rect = (sfIntRect){0, 0, MAP_VISIBLE_X, MAP_VISIBLE_Y};
    sfSprite_setTexture(dungeon->display->sprite, dungeon->display->texture,
        sfFalse);
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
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

void change_map(dungeon_t *dungeon, entity_t *player)
{
    if (ACTUAL_MAP.char_map[player->pos[1]]
        [player->pos[0]] == MAP_DOOR) {
        if (dungeon->display != NULL) {
            sfSprite_destroy(dungeon->display->sprite);
            sfTexture_destroy(dungeon->display->texture);
            free(dungeon->display);
        }
        change_coordinates(dungeon, player);
        get_sprite_map(dungeon, player);
        set_pnj_in_map(&ACTUAL_MAP, dungeon->pnjs);
    }
}

void main_display(dungeon_t *dungeon, entity_t *player, display_t *display)
{
    sfRenderWindow_drawSprite(display->window, dungeon->display->sprite, NULL);
    change_map(dungeon, player);
    player->rect = display_entity(display->window, player->clock,
        player->display[EXPLO_STATE], player->rect);
    sfRenderWindow_display(display->window);
    sfRenderWindow_clear(display->window, sfBlack);
}
