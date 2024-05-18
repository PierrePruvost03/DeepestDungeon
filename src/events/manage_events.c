/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "combat.h"
#include "sprites.h"

static maps_t *get_actual_map(dungeon_t *dungeon)
{
    maps_t *looking = NULL;

    for (int k = 0; k < NB_MAPS; k++) {
        looking = dungeon->maps[k];
        if (dungeon->id_actuall_map == looking->id)
            return looking;
    }
    return NULL;
}

static void run_rect_sprite(entity_t *entity, sfRenderWindow *window, dungeon_t *dungeon, sprite_t *sprite)
{
    maps_t *map = get_actual_map(dungeon);

    for (size_t i = 0; i < 6; i++) {
        if (entity->rect.left + 64 > 336)
            entity->rect.left = 16;
        else
            entity->rect.left += 64;
        sfSprite_setTextureRect(entity->display[EXPLO_STATE]->sprite,
            entity->rect);
        usleep(100000);
        if (entity->orientation == RIGHT)
            dungeon->rect.left = (entity->pos[0] * MAP_SQUARE) - (35 - (7 * i));
        else
            dungeon->rect.left = (entity->pos[0] * MAP_SQUARE) + (35 - (7 * i));
        dungeon->rect.top = entity->pos[1] * MAP_SQUARE;
        sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
        sfRenderWindow_drawSprite(window, sprite[TEST_BACKGROUND].sprite, NULL);
        sfRenderWindow_drawSprite(window, dungeon->display->sprite, NULL);
        sfRenderWindow_drawSprite(window, entity->display[EXPLO_STATE]->sprite,
            NULL);
        sfRenderWindow_display(window);
        sfRenderWindow_clear(window, sfBlack);
    }
}

static void movement_key(entity_t *player, sfRenderWindow *w, dungeon_t *dungeon, sprite_t *sprite)
{
    maps_t *map = get_actual_map(dungeon);

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        if (player->pos[1] > 0 && map->map[player->pos[1] - 1][player->pos[0]] != 'X') {
            player->pos[1] -= 1;
            player->rect = (sfIntRect){16, 0, 32, 32};
            sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
                player->rect);
            player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(ENTITY_EXPLO_SPRITE_FILEPATH[player->orientation], NULL);
            sfSprite_setTexture(player->display[EXPLO_STATE]->sprite, player->display[EXPLO_STATE]->texture, sfTrue);
            run_rect_sprite(player, w, dungeon, sprite);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        if (player->pos[1] < 19 && map->map[player->pos[1] + 1][player->pos[0]] != 'X') {
            player->pos[1] += 1;
            player->rect = (sfIntRect){16, 0, 32, 32};
            sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
                player->rect);
            player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(ENTITY_EXPLO_SPRITE_FILEPATH[player->orientation], NULL);
            sfSprite_setTexture(player->display[EXPLO_STATE]->sprite, player->display[EXPLO_STATE]->texture, sfTrue);
            run_rect_sprite(player, w, dungeon, sprite);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyQ)) {
        if (player->pos[0] > 0 && map->map[player->pos[1]][player->pos[0] - 1] != 'X') {
            player->pos[0] -= 1;
            player->orientation = LEFT;
            player->rect = (sfIntRect){16, 0, 32, 32};
            sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
                player->rect);
            player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(ENTITY_EXPLO_SPRITE_FILEPATH[LEFT], NULL);
            sfSprite_setTexture(player->display[EXPLO_STATE]->sprite, player->display[EXPLO_STATE]->texture, sfTrue);
            run_rect_sprite(player, w, dungeon, sprite);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        if (player->pos[0] < 19 && map->map[player->pos[1]][player->pos[0] + 1] != 'X') {
            player->pos[0] += 1;
            player->orientation = RIGHT;
            player->rect = (sfIntRect){16, 0, 32, 32};
            sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
                player->rect);
            player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(ENTITY_EXPLO_SPRITE_FILEPATH[RIGHT], NULL);
            sfSprite_setTexture(player->display[EXPLO_STATE]->sprite, player->display[EXPLO_STATE]->texture, sfTrue);
            run_rect_sprite(player, w, dungeon, sprite);
        }
    }
    player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(ENTITY_EXPLO_SPRITE_FILEPATH[IDLE_EXPLO + player->orientation], NULL);
    sfSprite_setTexture(player->display[EXPLO_STATE]->sprite, player->display[EXPLO_STATE]->texture, sfTrue);
    player->rect = (sfIntRect){0, 0, 32, 32};
    sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
        player->rect);
}

static void manage_keyboard_click(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    maps_t *map = get_actual_map(dungeon);

    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        parameters(window, sprites);
    movement_key(player, window, dungeon, sprites);
    //Set visible screenz
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    if (is_combat_start(dungeon, player) == sfTrue)
        combat_loop(window, player);
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void manage_mouse_click(sfRenderWindow *window, sprite_t *sprites)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(window);
}

void event_listener(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(window, sprites);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(window, sprites, player, dungeon);
    }
}
