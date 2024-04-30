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
static sfImage *draw_wall_square(int x, int y, char **map)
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
        return sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE, (sfColor){24, 19, 39, 255});
    return sfImage_createFromFile(BG_FILEPATH_ASSETS[WALL]);
}

static sfImage *draw_ground_square(sfTexture *texture, int map_x, int map_y)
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

static void draw_background_square(dungeon_t *dungeon, int bg_asset, int map_x, int map_y)
{
    sfImage *image = NULL;

    if (bg_asset == CHEST)
        sfTexture_updateFromImage(dungeon->display->texture, sfImage_createFromFile(BG_FILEPATH_ASSETS[ROCK_GROUND_1]),  map_x * MAP_SQUARE + MAP_VISIBLE_X / 2, map_y * MAP_SQUARE + MAP_VISIBLE_Y / 2);
    if (bg_asset == WALL)
        image = draw_wall_square(map_x, map_y, dungeon->maps[dungeon->id_actuall_map]->map);
    else if (bg_asset == EMPTY)
        image = sfImage_createFromColor(MAP_SQUARE, MAP_SQUARE, (sfColor){24, 19, 39, 255});
    else if (bg_asset == ROCK_GROUND_1)
        image = draw_ground_square(dungeon->display->texture, map_x, map_y);
    else
        image = sfImage_createFromFile(BG_FILEPATH_ASSETS[bg_asset]);
    sfTexture_updateFromImage(dungeon->display->texture, image,  map_x * MAP_SQUARE + MAP_VISIBLE_X / 2, map_y * MAP_SQUARE + MAP_VISIBLE_Y / 2);
    sfImage_destroy(image);
}

static void get_sprite_map_test(dungeon_t *dungeon, entity_t *player)
{
    char **map = dungeon->maps[dungeon->id_actuall_map]->map;

    dungeon->display = malloc(sizeof(sprite_t));
    dungeon->display->texture = sfTexture_create(MAP_VISIBLE_X * 2, MAP_VISIBLE_Y * 2);
    for (int x = 0; map[x] != NULL; ++x) {
        for (int y = 0; map[x][y] != '\0'; ++y) {
            if (map[x][y] == MAP_WALL && x != 0 && y != 0 && x != 19 && y != 19) {
                draw_background_square(dungeon, WALL, y, x);
            }
            else if (map[x][y] == MAP_FLOOR) {
                draw_background_square(dungeon, ROCK_GROUND_1, y, x);
            }
            else if (map[x][y] == MAP_CHEST) {
                draw_background_square(dungeon, CHEST, y, x);
            }
            else if (map[x][y] == MAP_MONSTER) {
                draw_background_square(dungeon, MONSTER, y, x);
            }
            else if (map[x][y] == MAP_PNJ) {
                draw_background_square(dungeon, ROCK_GROUND_2, y, x);
            }
            else if (map[x][y] == MAP_BOSS) {
                draw_background_square(dungeon, ROCK_GROUND_1, y, x);
            }
            else if (map[x][y] == MAP_DOOR) {
                draw_background_square(dungeon, ROCK_GROUND_2, y, x);
            }
            else
                draw_background_square(dungeon, EMPTY, y, x);
        }
    }
    player->pos[0] = 10;
    player->pos[1] = 10;
    dungeon->display->sprite = sfSprite_create();
    dungeon->rect = (sfIntRect){0, 0, MAP_VISIBLE_X, MAP_VISIBLE_Y};
    sfSprite_setTexture(dungeon->display->sprite, dungeon->display->texture, sfFalse);
    
    //Set Visible screen
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void change_map(dungeon_t *dungeon, entity_t *player)
{
    if (dungeon->maps[dungeon->id_actuall_map]->map[player->pos[1]][player->pos[0]] == MAP_DOOR) {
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
        sfRenderWindow_drawSprite(window, player->display[EXPLO_STATE]->sprite, NULL);
        /////////
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
