/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game_loop/launcher.c
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"

void display_loading(sfRenderWindow *window)
{
    sfSprite *sprite = sfSprite_create();
    sfTexture *t = sfTexture_createFromFile("assets/loading.png", NULL);
    int sizex = WIN_SIZE[0] / 2 - 400;
    int sizey = WIN_SIZE[1] / 2 - 100;
    sfVector2f pos = (sfVector2f){sizex, sizey};

    sfRenderWindow_clear(window, sfWhite);
    sfSprite_setTexture(sprite, t, sfTrue);
    sfSprite_setPosition(sprite, pos);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    sfRenderWindow_display(window);
    sfSprite_destroy(sprite);
    sfTexture_destroy(t);
}

static player_t *init_player(sprite_t *sprites)
{
    player_t *player = malloc(sizeof(player_t));
    int role = KNIGHT;

    player->role = role;
    player->attack_1 = 1;
    player->attack_2 = 3;
    player->attack_3 = 5;
    player->attack_4 = 10;
    player->player_sprite = sprites[KNIGHT];
    player->speed = 2;
    player->health = 70;
    player->energy = 0;
    player->pos = malloc(sizeof(int) * 2);
    player->pos[0] = 0;
    player->pos[1] = 1;
    return player;
}

int game_launcher(void)
{
    int status = 0;
    sfRenderWindow* window = NULL;
    sprite_t *sprites = NULL;
    player_t *player = NULL;

    window = sfRenderWindow_create((sfVideoMode){WIN_SIZE[0], WIN_SIZE[1], 32},
        "MY PAINT", sfResize | sfClose, NULL);
    if (!window)
        return 84;
    sfRenderWindow_setFramerateLimit(window, FPS);
    display_loading(window);
    sprites = init_spritesarray();
    player = init_player(sprites);
    status = game(window, sprites, player);
    destroy_sprites(sprites);
    sfRenderWindow_destroy(window);
    free(player);
    return status;
}
