/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** display/display_game.c
*/

#include "game.h"
#include "entity.h"

#include <stdio.h>

sfImage *draw_wall(int x, int y, char **map)
{
    if (x == 1 && y == 1)
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_TOP_LEFT]);
    if (x == 18 && y == 1)
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_TOP_RIGHT]);
    if (x == 18 && y == 17)
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_BOTTOM_RIGHT]);
    if (x == 1 && y == 17)
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_BOTTOM_LEFT]);
    if (x == 18 && (y > 1 && y < 18))
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_RIGHT]);
    if (x == 1 && (y > 1 && y < 18))
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_LEFT]);
    if (y == 18 && (x > 1 && x < 18))
        return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL_BOTTOM]);
    if ((x == 1 && y == 18) || (x == 18 && y == 18))
        return sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE,
            (sfColor){24, 19, 39, 255});
    return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL]);
}

sfImage *draw_ground(sfTexture *texture, int map_x, int map_y)
{
    sfImage *image = NULL;
    int rand = 0;

    rand = arc4random() % 1000 + 1;
    if (rand >= 990) {
        image = sfImage_createFromFile(BG_FILEPATH_ASSETS[ROCK_GROUND_3]);
    } else if (rand >= 940)
        image = sfImage_createFromFile(BG_FILEPATH_ASSETS[ROCK_GROUND_2]);
    else
        image = sfImage_createFromFile(BG_FILEPATH_ASSETS[ROCK_GROUND_1]);
    return image;
}

void draw_bg_square(dungeon_t *dungeon, int bg_asset, int x, int y)
{
    sfImage *img = NULL;
    int size_x = x * MAP_SQUARE + MAP_VISIBLE_X / 2;
    int size_y = y * MAP_SQUARE + MAP_VISIBLE_Y / 2;

    if (bg_asset == CHEST)
        sfTexture_updateFromImage(dungeon->display->texture,
        sfImage_createFromFile(BG_FILEPATH_ASSETS[ROCK_GROUND_1]),
        size_x, size_y);
    if (bg_asset == WALL)
        img = draw_wall(x, y, ACTUAL_MAP.char_map);
    if (bg_asset == EMPTY)
        img = sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE,
            (sfColor){24, 19, 39, 255});
    if (bg_asset == PNJ)
        img = sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE,
            (sfColor){255, 19, 39, 255});
    if (bg_asset == FOUNTAIN)
        img = sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE, sfGreen);
    if (bg_asset == ROCK_GROUND_1)
        img = draw_ground(dungeon->display->texture, x, y);
    if (img == NULL)
        img = sfImage_createFromFile(BG_FILEPATH_ASSETS[bg_asset]);
    sfTexture_updateFromImage(dungeon->display->texture, img, size_x, size_y);
    sfImage_destroy(img);
}

void draw_square(dungeon_t *dungeon, char **map, int x, int y)
{
    if (map[y][x] == MAP_WALL && y != 0 && x != 0 && y != 19 && x != 19)
        return draw_bg_square(dungeon, WALL, x, y);
    if (map[y][x] == MAP_FLOOR)
        return draw_bg_square(dungeon, ROCK_GROUND_1, x, y);
    if (map[y][x] == MAP_CHEST)
        return draw_bg_square(dungeon, CHEST, x, y);
    if (map[y][x] == MAP_MONSTER)
        return draw_bg_square(dungeon, MONSTER, x, y);
    if (map[y][x] == MAP_PNJ)
        return draw_bg_square(dungeon, PNJ, x, y);
    if (map[y][x] == MAP_BOSS)
        return draw_bg_square(dungeon, ROCK_GROUND_1, x, y);
    if (map[y][x] == MAP_DOOR)
        return draw_bg_square(dungeon, ROCK_GROUND_2, x, y);
    if (map[y][x] == MAP_HEAL)
        return draw_bg_square(dungeon, FOUNTAIN, x, y);
    draw_bg_square(dungeon, EMPTY, x, y);
}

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
    //Set Visible screen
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

void change_coordinates(dungeon_t *dungeon, entity_t *player)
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

void display_player(sfRenderWindow *window, entity_t *player)
{
    sfTime time;

    time = sfClock_getElapsedTime(player->clock);
    if (time.microseconds > 500000) {
        if (player->rect.left + 32 > 96)
            player->rect.left = 0;
        else
            player->rect.left += 32;
        sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
            player->rect);
        sfClock_restart(player->clock);
    }
    sfRenderWindow_drawSprite(window, player->display[EXPLO_STATE]->sprite, NULL);
}

void main_display(dungeon_t *dungeon, entity_t *player, display_t *display)
{
    sfRenderWindow_drawSprite(display->window, dungeon->display->sprite, NULL);
    change_map(dungeon, player);
    display_player(display->window, player);
    sfRenderWindow_display(display->window);
    sfRenderWindow_clear(display->window, sfBlack);
}
