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
static void draw_square_in_image(sfImage *image, sfColor color, int map_x, int map_y)
{
    for (int x = 0; x < 40; ++x) {
        for (int y = 0; y < 40; ++y) {
            sfImage_setPixel(image, map_x * 40 + x, map_y * 40 + y, color);
        } 
    }
}

static sfSprite *get_sprite_map_test(dungeon_t *dungeon, entity_t *player)
{
    sfSprite *sprite = sfSprite_create();
    sfTexture *texture = NULL;
    sfImage *image = sfImage_createFromColor(40 * 20, 40 * 20, sfBlack);
    char **map = dungeon->maps[dungeon->id_actuall_map]->map;

    for (int x = 0; map[x] != NULL; ++x) {
        for (int y = 0; map[x][y] != '\0'; ++y) {
            if (map[x][y] == MAP_WALL) {
                draw_square_in_image(image, (sfColor){50,50,50,255}, y, x);
            }
            if (map[x][y] == MAP_FLOOR) {
                draw_square_in_image(image, (sfColor){150,150,150,255}, y, x);
            }
            if (map[x][y] == MAP_CHEST) {
                draw_square_in_image(image, (sfColor){255,220,20,255}, y, x);
            }
            if (map[x][y] == MAP_MONSTER) {
                draw_square_in_image(image, (sfColor){20,100,30,255}, y, x);
            }
            if (map[x][y] == MAP_PNJ) {
                draw_square_in_image(image, (sfColor){0,0,150,255}, y, x);
            }
            if (map[x][y] == MAP_BOSS) {
                draw_square_in_image(image, (sfColor){210,0,0,255}, y, x);
            }
            if (map[x][y] == MAP_DOOR) {
                draw_square_in_image(image, (sfColor){110,40,0,255}, y, x);
            }
        }
    }
    player->pos[0] = 10;
    player->pos[1] = 10;
    texture = sfTexture_createFromImage(image, NULL);
    sfSprite_setTexture(sprite, texture, sfFalse);
    sfSprite_setPosition(sprite, (sfVector2f){550, 100});
    return sprite;
}

static void display_player_test(sfRenderWindow *window, entity_t *player)
{
    sfSprite_setPosition(player->sprite->sprite, (sfVector2f){550 + 40 * player->pos[0], 100 + 40 * player->pos[1]});
    sfRenderWindow_drawSprite(window, player->sprite->sprite, NULL);
}

static void change_map(dungeon_t *dungeon, entity_t *player, sfSprite *map_test)
{
    if (dungeon->maps[dungeon->id_actuall_map]->map[player->pos[1]][player->pos[0]] == MAP_DOOR) {
        free(map_test);
        if (dungeon->id_actuall_map == NB_MAPS_LEVEL - 1)
            dungeon->id_actuall_map = 0;
        else
            dungeon->id_actuall_map += 1;
        map_test = get_sprite_map_test(dungeon, player);
    }
}
///////////////////TEST FIN//////////////////////

int game(sfRenderWindow *window, sprite_t *sprites, entity_t *player)
{
    dungeon_t *dungeon = setup_dungeon();
    sfSprite *map_test = get_sprite_map_test(dungeon, player);

    if (!window || dungeon == NULL)
        return 84;
    while (sfRenderWindow_isOpen(window)) {
        event_listener(window, sprites, player, dungeon);
        display(window, sprites);
        //TESTS//
        change_map(dungeon, player, map_test);
        sfRenderWindow_drawSprite(window, map_test, NULL);
        display_player_test(window, player);
        /////////
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
