/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game/gameloop.c
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"
#include "my.h"

///////////////////TEST DEBUT//////////////////////
static sfImage *draw_wall(int x, int y, char **map)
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

static sfImage *draw_ground(sfTexture *texture, int map_x, int map_y)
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

static void draw_bg_square(dungeon_t *dungeon, int bg_asset, int x, int y)
{
    sfImage *img = NULL;
    int size_x = x * MAP_SQUARE + MAP_VISIBLE_X / 2;
    int size_y = y * MAP_SQUARE + MAP_VISIBLE_Y / 2;

    if (bg_asset == CHEST)
        sfTexture_updateFromImage(dungeon->display->texture,
        sfImage_createFromFile(BG_FILEPATH_ASSETS[ROCK_GROUND_1]),
        size_x, size_y);
    if (bg_asset == WALL)
        img = draw_wall(x, y, dungeon->maps[dungeon->id_actuall_map]->map);
    if (bg_asset == EMPTY)
        img = sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE,
            (sfColor){24, 19, 39, 255});
    if (bg_asset == PNJ)
        img = sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE,
            (sfColor){255, 19, 39, 255});
    if (bg_asset == ROCK_GROUND_1)
        img = draw_ground(dungeon->display->texture, x, y);
    if (img == NULL)
        img = sfImage_createFromFile(BG_FILEPATH_ASSETS[bg_asset]);
    sfTexture_updateFromImage(dungeon->display->texture, img, size_x, size_y);
    sfImage_destroy(img);
}

static void draw_square(dungeon_t *dungeon, char **map, int x, int y)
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
    draw_bg_square(dungeon, EMPTY, x, y);
}

static void get_sprite_map_test(dungeon_t *dungeon, entity_t *player)
{
    char **map = dungeon->maps[dungeon->id_actuall_map]->map;

    dungeon->display = malloc(sizeof(sprite_t));
    dungeon->display->texture = sfTexture_create(MAP_VISIBLE_X * 2,
        MAP_VISIBLE_Y * 2);
    for (int y = 0; map[y] != NULL; ++y) {
        for (int x = 0; map[y][x] != '\0'; ++x) {
            draw_square(dungeon, map, x, y);
        }
    }
    player->pos[0] = 10;
    player->pos[1] = 10;
    dungeon->display->sprite = sfSprite_create();
    dungeon->rect = (sfIntRect){0, 0, MAP_VISIBLE_X, MAP_VISIBLE_Y};
    sfSprite_setTexture(dungeon->display->sprite, dungeon->display->texture,
        sfFalse);
    //Set Visible screen
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void change_map(dungeon_t *dungeon, entity_t *player)
{
    if (dungeon->maps[dungeon->id_actuall_map]->map[player->pos[1]]
        [player->pos[0]] == MAP_DOOR) {
        if (dungeon->display != NULL) {
            sfSprite_destroy(dungeon->display->sprite);
            sfTexture_destroy(dungeon->display->texture);
            free(dungeon->display);
        }
        if (dungeon->id_actuall_map == NB_MAPS_LEVEL - 1)
            dungeon->id_actuall_map = 0;
        else
            dungeon->id_actuall_map += 1;
        get_sprite_map_test(dungeon, player);
    }
}

static void move_display_player(sfRenderWindow *window, entity_t *player)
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
///////////////////TEST FIN//////////////////////
int game(sfRenderWindow *window, sprite_t *sprites, entity_t *player)
{
    dungeon_t *dungeon = setup_dungeon();

    get_sprite_map_test(dungeon, player);
    if (!window || dungeon == NULL)
        return 84;
    while (sfRenderWindow_isOpen(window)) {
        event_listener(window, sprites, player, dungeon);
        display(window, sprites);
        //TESTS//
        change_map(dungeon, player);
        sfRenderWindow_drawSprite(window, dungeon->display->sprite, NULL);
        move_display_player(window, player);
        /////////
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
