/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game_loop/launcher.c
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"
#include "my.h"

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

static void destroy_entities(sprite_t *sprites, sfRenderWindow* window,
    entity_t *player)
{
    logs(INFO, "Destroying game entities...");
    logs(INFO, "Starting sprites destruction...");
    destroy_sprites(sprites);
    logs(SUCCESS, "All sprites destructed");
    logs(INFO, "Destroying game window...");
    sfRenderWindow_destroy(window);
    logs(SUCCESS, "Game window destroyed");
    logs(INFO, "Destroying player entity...");
    free(player);
    logs(SUCCESS, "Player entity destroyed");
    logs(SUCCESS, "All game entities destroyed");
}

int game_launcher(void)
{
    int status = 0;
    sfRenderWindow* window = NULL;
    sprite_t *sprites = NULL;
    entity_t *player = NULL;

    logs(INFO, "Launching game entities...");
    window = sfRenderWindow_create((sfVideoMode){WIN_SIZE[0], WIN_SIZE[1], 32},
        "MY RPG", sfResize | sfClose, NULL);
    if (!window)
        return 84;
    sfRenderWindow_setFramerateLimit(window, FPS);
    display_loading(window);
    sprites = init_spritesarray();
    player = setting_entity_from_file(WIZARD_WANDERER);
    logs(SUCCESS, "Game entities launched");
    status = game(window, sprites, player);
    destroy_entities(sprites, window, player);
    return status;
}
