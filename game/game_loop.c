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
    for (int x = 0; x < MAP_SQUARE; ++x) {
        for (int y = 0; y < MAP_SQUARE; ++y) {
            sfImage_setPixel(image, map_x * MAP_SQUARE + x + MAP_VISIBLE_X / 2, map_y * MAP_SQUARE + y + MAP_VISIBLE_Y / 2, color);
        } 
    }
}

static void get_sprite_map_test(dungeon_t *dungeon, entity_t *player)
{
    sfImage *image = sfImage_createFromColor(MAP_VISIBLE_X * 2, MAP_VISIBLE_Y * 2, sfBlack);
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
    dungeon->display = malloc(sizeof(sprite_t));
    dungeon->display->sprite = sfSprite_create();
    dungeon->rect = (sfIntRect){0, 0, MAP_VISIBLE_X, MAP_VISIBLE_Y};
    dungeon->display->texture = sfTexture_createFromImage(image, NULL);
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
        sfRenderWindow_drawSprite(window, player->display->sprite, NULL);
        /////////
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
    return 0;
}
