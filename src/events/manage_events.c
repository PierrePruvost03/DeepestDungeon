/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "combat.h"
#include "sprites.h"

maps_t *get_actual_map(dungeon_t *dungeon)
{
    maps_t *looking = NULL;

    for (int k = 0; k < NB_MAPS; k++) {
        looking = dungeon->maps[k];
        if (dungeon->id_actuall_map == looking->id)
            return looking;
    }
    return NULL;
}

static void set_rect_entity(entity_t *p)
{
    p->rect = (sfIntRect){16, 32, 32, 32};
    sfSprite_setTextureRect(p->display[EXPLO_STATE]->sprite,
        p->rect);
    p->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
        ENTITY_EXPLO_SPRITE_FILEPATH[p->orientation], NULL);
    sfSprite_setTexture(p->display[EXPLO_STATE]->sprite,
        p->display[EXPLO_STATE]->texture, sfTrue);
}

static void actu_rect_dungeon(dungeon_t *d, entity_t *entity, int i)
{
        if (entity->movement == RIGHT)
            d->rect.left = (entity->pos[0] * MAP_SQUARE) - (35 - (7 * i));
        if (entity->movement == LEFT)
            d->rect.left = (entity->pos[0] * MAP_SQUARE) + (35 - (7 * i));
        if (entity->movement == UP)
            d->rect.top = (entity->pos[1] * MAP_SQUARE) + (35 - (7 * i));
        if (entity->movement == DOWN)
            d->rect.top = (entity->pos[1] * MAP_SQUARE) - (35 - (7 * i));
        sfSprite_setTextureRect(d->display->sprite, d->rect);
}

static void run_rect_sprite(entity_t *e, sfRenderWindow *w,
    dungeon_t *dungeon, sprite_t *sprite)
{
    maps_t *map = get_actual_map(dungeon);

    set_rect_entity(e);
    for (size_t i = 0; i < 6; i++) {
        if (e->rect.left + 64 > 336)
            e->rect.left = 16;
        else
            e->rect.left += 64;
        sfSprite_setTextureRect(e->display[EXPLO_STATE]->sprite,
            e->rect);
        usleep(100000);
        actu_rect_dungeon(dungeon, e, i);
        sfRenderWindow_drawSprite(w, sprite[TEST_BACKGROUND].sprite, NULL);
        sfRenderWindow_drawSprite(w, dungeon->display->sprite, NULL);
        sfRenderWindow_drawSprite(w, e->display[EXPLO_STATE]->sprite, NULL);
        sfRenderWindow_display(w);
        sfRenderWindow_clear(w, sfBlack);
    }
}

static void up_down(entity_t *p, sfRenderWindow *w, dungeon_t *d, sprite_t *s)
{
    maps_t *map = get_actual_map(d);

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        if (p->pos[1] > 0 && map->map[p->pos[1] - 1][p->pos[0]] != 'X') {
            p->pos[1] -= 1;
            p->movement = UP;
            run_rect_sprite(p, w, d, s);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        if (p->pos[1] < 19 && map->map[p->pos[1] + 1][p->pos[0]] != 'X') {
            p->pos[1] += 1;
            p->movement = DOWN;
            run_rect_sprite(p, w, d, s);
        }
    }
}

static void r_left(entity_t *p, sfRenderWindow *w, dungeon_t *d, sprite_t *s)
{
    maps_t *map = get_actual_map(d);

    if (sfKeyboard_isKeyPressed(sfKeyQ)) {
        if (p->pos[0] > 0 && map->map[p->pos[1]][p->pos[0] - 1] != 'X') {
            p->pos[0] -= 1;
            p->orientation = LEFT;
            p->movement = LEFT;
            run_rect_sprite(p, w, d, s);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        if (p->pos[0] < 19 && map->map[p->pos[1]][p->pos[0] + 1] != 'X') {
            p->pos[0] += 1;
            p->orientation = RIGHT;
            p->movement = RIGHT;
            run_rect_sprite(p, w, d, s);
        }
    }
}

static void move_key(entity_t *p, sfRenderWindow *w, dungeon_t *d, sprite_t *s)
{
    up_down(p, w, d, s);
    r_left(p, w, d, s);
    p->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
        ENTITY_EXPLO_SPRITE_FILEPATH[IDLE_EXPLO + p->orientation], NULL);
    sfSprite_setTexture(p->display[EXPLO_STATE]->sprite,
        p->display[EXPLO_STATE]->texture, sfTrue);
    p->rect = (sfIntRect){0, 0, 32, 32};
    sfSprite_setTextureRect(p->display[EXPLO_STATE]->sprite,
        p->rect);
}

static void manage_keyboard_click(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, dungeon_t *dungeon)
{
    maps_t *map = get_actual_map(dungeon);

    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        parameters(window, sprites);
    move_key(player, window, dungeon, sprites);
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
        manage_pnj(dungeon, player, window, sprites);
    }
}
