/*
** EPITECH PROJECT, 2024
** draw_map
** File description:
** functions to draw map rpg
*/

#include "entity.h"
#include "game.h"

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
