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
#include "tuto.h"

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

static void destroy_game(display_t *display, entity_t *player)
{
    logs(INFO, "Destroying game entities...");
    logs(INFO, "Starting sprites destruction...");
    destroy_sprites(display->tab, SIZE_TAB);
    free_sounds(display->sounds);
    logs(SUCCESS, "All sprites destructed");
    logs(INFO, "Destroying game window...");
    sfRenderWindow_destroy(display->window);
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
    display_t *display = NULL;
    entity_t *player = NULL;
    int hero = 0;

    logs(INFO, "Launching game entities...");
    window = sfRenderWindow_create((sfVideoMode){WIN_SIZE[0], WIN_SIZE[1], 32},
        "MY RPG", sfResize | sfClose, NULL);
    if (!window)
        return 84;
    sfRenderWindow_setFramerateLimit(window, FPS);
    display_loading(window);
    display = setup_display(window);
    //tuto_loop(display);
    hero = hero_selection(display);
    printf("hero = %d\n", hero);
    if (hero == -1)
        return status;
    player = setting_entity_from_file(hero);
    logs(SUCCESS, "Game entities launched");
    status = game(display, player);
    destroy_game(display, player);
    return status;
}
