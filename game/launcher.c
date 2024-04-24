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

int game_launcher(void)
{
    int status = 0;
    sfRenderWindow* window = NULL;
    sprite_t *sprites = NULL;
    entity_t *player = NULL;

    window = sfRenderWindow_create((sfVideoMode){WIN_SIZE[0], WIN_SIZE[1], 32},
        "MY PAINT", sfResize | sfClose, NULL);
    if (!window)
        return 84;
    sfRenderWindow_setFramerateLimit(window, FPS);
    display_loading(window);
    sprites = init_spritesarray();
    player = setting_entity_from_file(WIZARD);
    status = game(window, sprites, player);
    destroy_sprites(sprites);
    sfRenderWindow_destroy(window);
    free(player);
    return status;
}
