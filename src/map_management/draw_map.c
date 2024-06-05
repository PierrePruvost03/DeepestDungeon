/*
** EPITECH PROJECT, 2024
** draw_map
** File description:
** functions to draw map rpg
*/

#include "entity.h"
#include "game.h"

static sprite_t create_sprites_square(int asset, int x, int y)
{
    sfVector2f size;
    sprite_t square;

    square.sprite = sfSprite_create();
    square.texture = sfTexture_createFromFile(BG_FILEPATH_ASSETS[asset],
        NULL);
    sfSprite_setTexture(square.sprite, square.texture, sfTrue);
    sfSprite_setPosition(square.sprite,
        (sfVector2f){x * MAP_SQUARE, y * MAP_SQUARE});
    size.x = MAP_SQUARE / BG_SIZE_ASSETS[asset].x;
    size.y = MAP_SQUARE / BG_SIZE_ASSETS[asset].y;
    sfSprite_scale(square.sprite, size);
    return square;
}

static sprite_t create_entity_square(int asset, int x, int y)
{
    sfVector2f size;
    sprite_t square;

    square.sprite = sfSprite_create();
    square.texture = sfTexture_createFromFile(BG_FILEPATH_ASSETS[asset],
        NULL);
    sfSprite_setTexture(square.sprite, square.texture, sfFalse);
    sfSprite_setTextureRect(square.sprite, (sfIntRect){0, 0, 32, 32});
    sfSprite_setPosition(square.sprite,
        (sfVector2f){x * MAP_SQUARE, y * MAP_SQUARE});
    size.x = MAP_SQUARE / BG_SIZE_ASSETS[asset].x;
    size.y = MAP_SQUARE / BG_SIZE_ASSETS[asset].y;
    sfSprite_scale(square.sprite, size);
    return square;
}

static sprite_t get_wall_2(int x, int y)
{
    sprite_t square;

    if (x == 18 && (y > 1 && y < 18))
        return create_sprites_square(WALL_RIGHT, x, y);
    if (x == 1 && (y > 1 && y < 18))
        return create_sprites_square(WALL_LEFT, x, y);
    if (y == 18 && (x > 1 && x < 18))
        return create_sprites_square(WALL_BOTTOM, x, y);
    if ((x == 1 && y == 18) || (x == 18 && y == 18))
        return create_sprites_square(EMPTY, x, y);
    return create_sprites_square(WALL, x, y);
}

static sprite_t get_wall(int x, int y)
{
    sprite_t square;

    if (x == 1 && y == 1)
        return create_sprites_square(WALL_TOP_LEFT, x, y);
    if (x == 18 && y == 1)
        return create_sprites_square(WALL_TOP_RIGHT, x, y);
    if (x == 18 && y == 17)
        return create_sprites_square(WALL_BOTTOM_RIGHT, x, y);
    if (x == 1 && y == 17)
        return create_sprites_square(WALL_BOTTOM_LEFT, x, y);
    return get_wall_2(x, y);
}

static sprite_t get_door(int x, int y)
{
    if (y == 0)
        return create_sprites_square(DOOR_TOP, x, y);
    else if (x == 0)
        return create_sprites_square(DOOR_LEFT, x, y);
    else if (x == SIZE_MAP - 1)
        return create_sprites_square(DOOR_RIGHT, x, y);
    else
        return create_sprites_square(DOOR_BOT, x, y);
}

sprite_t get_ground(int map_x, int map_y)
{
    int rand = 0;

    rand = arc4random() % 1000 + 1;
    if (rand >= 990)
        return create_sprites_square(ROCK_GROUND_3, map_x, map_y);
    else if (rand >= 940)
        return create_sprites_square(ROCK_GROUND_2, map_x, map_y);
    else
        return create_sprites_square(ROCK_GROUND_1, map_x, map_y);
}

int draw_square(dungeon_t *dungeon, int index, int x, int y)
{
    printf("char: \'%c\'\n", ACTUAL_MAP.char_map[y][x]);
    if (ACTUAL_MAP.char_map[y][x] == MAP_WALL && y != 0 && x != 0 && y != 19 && x != 19)
        dungeon->display[index] = get_wall(x, y);
    else if (ACTUAL_MAP.char_map[y][x] == MAP_FLOOR)
        dungeon->display[index] = get_ground(x, y);
    else if (ACTUAL_MAP.char_map[y][x] == MAP_DOOR)
        dungeon->display[index] = get_door(x, y);
    else if (ACTUAL_MAP.char_map[y][x] == MAP_CHEST)
        dungeon->display[index] = create_sprites_square(CHEST, x, y);
    else if (ACTUAL_MAP.char_map[y][x] == MAP_MONSTER) {
        dungeon->display[index] = get_ground(x, y);
        index += 1;
        dungeon->display[index] = create_entity_square(MONSTER, x, y);
    } else if (ACTUAL_MAP.char_map[y][x] == MAP_PNJ) {
        dungeon->display[index] = get_ground(x, y);
        index += 1;
        dungeon->display[index] = create_entity_square(PNJ, x, y);
    } else if (ACTUAL_MAP.char_map[y][x] == MAP_BOSS) {
        dungeon->display[index] = get_ground(x, y);
        index += 1;
        dungeon->display[index] = create_entity_square(MONSTER, x, y);
    } else if (ACTUAL_MAP.char_map[y][x] == MAP_HEAL)
        dungeon->display[index] = create_sprites_square(FOUNTAIN, x, y);
    else
        dungeon->display[index] = create_sprites_square(EMPTY, x, y);
    return index + 1;
}
