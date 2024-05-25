/*
** EPITECH PROJECT, 2024
** draw_map
** File description:
** functions to draw map rpg
*/

#include "entity.h"
#include "game.h"

static void create_sprites_square(sprite_t *square, int asset, int x, int y)
{
    sfVector2f size;

    square->sprite = sfSprite_create();
    square->texture = sfTexture_createFromFile(BG_FILEPATH_ASSETS[asset],
        NULL);
    sfSprite_setTexture(square->sprite, square->texture, sfTrue);
    sfSprite_setPosition(square->sprite,
        (sfVector2f){x * MAP_SQUARE, y * MAP_SQUARE});
    size.x = MAP_SQUARE / BG_SIZE_ASSETS[asset].x;
    size.y = MAP_SQUARE / BG_SIZE_ASSETS[asset].y;
    sfSprite_scale(square->sprite, size);
}

static void create_entity_square(sprite_t *square, int asset, int x, int y)
{
    sfVector2f size;

    square->sprite = sfSprite_create();
    square->texture = sfTexture_createFromFile(BG_FILEPATH_ASSETS[asset],
        NULL);
    sfSprite_setTexture(square->sprite, square->texture, sfFalse);
    sfSprite_setTextureRect(square->sprite, (sfIntRect){0, 0, 32, 32});
    sfSprite_setPosition(square->sprite,
        (sfVector2f){x * MAP_SQUARE, y * MAP_SQUARE});
    size.x = MAP_SQUARE / BG_SIZE_ASSETS[asset].x;
    size.y = MAP_SQUARE / BG_SIZE_ASSETS[asset].y;
    sfSprite_scale(square->sprite, size);
}

static sprite_t get_wall_2(int x, int y, char **map)
{
    sprite_t square;

    if (x == 18 && (y > 1 && y < 18)) {
        create_sprites_square(&square, WALL_RIGHT, x, y);
        return square;
    }
    if (x == 1 && (y > 1 && y < 18)) {
        create_sprites_square(&square, WALL_LEFT, x, y);
        return square;
    }
    if (y == 18 && (x > 1 && x < 18)) {
        create_sprites_square(&square, WALL_BOTTOM, x, y);
        return square;
    }
    if ((x == 1 && y == 18) || (x == 18 && y == 18)) {
        create_sprites_square(&square, EMPTY, x, y);
        return square;
    }
    create_sprites_square(&square, WALL, x, y);
    return square;
}

static sprite_t get_wall(int x, int y, char **map)
{
    sprite_t square;

    if (x == 1 && y == 1) {
        create_sprites_square(&square, WALL_TOP_LEFT, x, y);
        return square;
    }
    if (x == 18 && y == 1) {
        create_sprites_square(&square, WALL_TOP_RIGHT, x, y);
        return square;
    }
    if (x == 18 && y == 17) {
        create_sprites_square(&square, WALL_BOTTOM_RIGHT, x, y);
        return square;
    }
    if (x == 1 && y == 17) {
        create_sprites_square(&square, WALL_BOTTOM_LEFT, x, y);
        return square;
    }
    square = get_wall_2(x, y, map);
    return square;
}

static sprite_t get_door(int x, int y)
{
    sprite_t square;

    if (y == 0)
        create_sprites_square(&square, DOOR_TOP, x, y);
    else if (x == 0)
        create_sprites_square(&square, DOOR_LEFT, x, y);
    else if (x == SIZE_MAP - 1)
        create_sprites_square(&square, DOOR_RIGHT, x, y);
    else
        create_sprites_square(&square, DOOR_BOT, x, y);
    return square;
}

static sprite_t get_ground(int map_x, int map_y)
{
    sprite_t square;
    int rand = 0;

    rand = arc4random() % 1000 + 1;
    if (rand >= 990) {
        create_sprites_square(&square, ROCK_GROUND_3, map_x, map_y);
        return square;
    } else if (rand >= 940) {
        create_sprites_square(&square, ROCK_GROUND_2, map_x, map_y);
        return square;
    } else
        create_sprites_square(&square, ROCK_GROUND_1, map_x, map_y);
    return square;
}

static sprite_t draw_bg_square(dungeon_t *dungeon, int bg_asset, int x, int y)
{
    sprite_t square;

    if (bg_asset == WALL)
        square = get_wall(x, y, ACTUAL_MAP.char_map);
    if (bg_asset == ROCK_GROUND_1)
        square = get_ground(x, y);
    if (bg_asset == EMPTY)
        create_sprites_square(&square, EMPTY, x, y);
    if (bg_asset == PNJ)
        create_entity_square(&square, PNJ, x, y);
    if (bg_asset == FOUNTAIN)
        create_sprites_square(&square, FOUNTAIN, x, y);
    if (bg_asset == MONSTER)
        create_sprites_square(&square, MONSTER, x, y);
    if (bg_asset == DOOR_TOP)
        square = get_door(x, y);
    if (bg_asset == CHEST)
        create_sprites_square(&square, CHEST, x, y);
    return square;
}

sprite_t draw_square(dungeon_t *dungeon, char **map, int x, int y)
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
        return draw_bg_square(dungeon, MONSTER, x, y);
    if (map[y][x] == MAP_DOOR)
        return draw_bg_square(dungeon, DOOR_TOP, x, y);
    if (map[y][x] == MAP_HEAL)
        return draw_bg_square(dungeon, FOUNTAIN, x, y);
    return draw_bg_square(dungeon, EMPTY, x, y);
}
