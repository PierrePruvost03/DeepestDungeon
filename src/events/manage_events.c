/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** events/manage_events.c
*/

#include "game.h"
#include "combat.h"
#include "sprites.h"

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

static void actu_rect_dungeon(dungeon_t *dungeon, entity_t *entity, int i)
{
    if (entity->movement == RIGHT)
        dungeon->rect.left += 10;
    if (entity->movement == LEFT)
        dungeon->rect.left -= 10;
    if (entity->movement == UP)
        dungeon->rect.top -= 10;
    if (entity->movement == DOWN)
        dungeon->rect.top += 10;
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void move_rect(dungeon_t *dungeon, entity_t *entity, sfTime time,
    int i)
{
    if (time.microseconds > 99999) {
        if (entity->rect.left + 64 > 336)
            entity->rect.left = 16;
        else
            entity->rect.left += 64;
        sfClock_restart(entity->clock);
        actu_rect_dungeon(dungeon, entity, i);
    }
}

static void run_rect_sprite(entity_t *entity, display_t *display,
    dungeon_t *dungeon)
{
    sfClock *clock = sfClock_create();
    sfTime anim_time = sfClock_getElapsedTime(clock);
    sfTime time_player;

    set_rect_entity(entity);
    for (size_t i = 0; anim_time.microseconds < 500000; i++) {
        anim_time = sfClock_getElapsedTime(clock);
        time_player = sfClock_getElapsedTime(entity->clock);
        move_rect(dungeon, entity, time_player, i);
        sfSprite_setTextureRect(entity->display[EXPLO_STATE]->sprite,
            entity->rect);
        sfRenderWindow_drawSprite(display->window, dungeon->display->sprite,
            NULL);
        sfRenderWindow_drawSprite(display->window,
            entity->display[EXPLO_STATE]->sprite, NULL);
        sfRenderWindow_display(display->window);
        sfRenderWindow_clear(display->window, sfBlack);
    }
    sfClock_destroy(clock);
}

static void up_down(entity_t *p, display_t *display, dungeon_t *dungeon)
{
    maps_t map = ACTUAL_MAP;

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        if (p->pos[1] > 0 && map.char_map[p->pos[1] - 1][p->pos[0]] != 'X') {
            p->pos[1] -= 1;
            p->movement = UP;
            run_rect_sprite(p, display, dungeon);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        if (p->pos[1] < 19 && map.char_map[p->pos[1] + 1][p->pos[0]] != 'X') {
            p->pos[1] += 1;
            p->movement = DOWN;
            run_rect_sprite(p, display, dungeon);
        }
    }
}

static void r_left(entity_t *p, display_t *display, dungeon_t *dungeon)
{
    maps_t map = ACTUAL_MAP;

    if (sfKeyboard_isKeyPressed(sfKeyQ)) {
        if (p->pos[0] > 0 && map.char_map[p->pos[1]][p->pos[0] - 1] != 'X') {
            p->pos[0] -= 1;
            p->orientation = LEFT;
            p->movement = LEFT;
            run_rect_sprite(p, display, dungeon);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        if (p->pos[0] < 19 && map.char_map[p->pos[1]][p->pos[0] + 1] != 'X') {
            p->pos[0] += 1;
            p->orientation = RIGHT;
            p->movement = RIGHT;
            run_rect_sprite(p, display, dungeon);
        }
    }
}

static void move_key(entity_t *player, display_t *display, dungeon_t *dungeon)
{
    up_down(player, display, dungeon);
    r_left(player, display, dungeon);
    player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
        ENTITY_EXPLO_SPRITE_FILEPATH[IDLE_EXPLO + player->orientation], NULL);
    sfSprite_setTexture(player->display[EXPLO_STATE]->sprite,
        player->display[EXPLO_STATE]->texture, sfTrue);
    player->rect = (sfIntRect){0, 0, 32, 32};
    sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
        player->rect);
}

static void manage_keyboard_click(display_t *display,
    entity_t *player, dungeon_t *dungeon)
{
    maps_t map = ACTUAL_MAP;

    if (sfKeyboard_isKeyPressed(sfKeyEscape))
        parameters(display);
    if (sfKeyboard_isKeyPressed(sfKeyTab)) {
        usleep(100000);
        inventory(display, player);
    }
    move_key(player, display, dungeon);
    dungeon->rect.left = player->pos[0] * MAP_SQUARE;
    dungeon->rect.top = player->pos[1] * MAP_SQUARE;
    if (is_combat_start(dungeon, player) == sfTrue) {
        sfMusic_pause(display->sounds[BG_MUSIC_WAV]);
        combat_loop(display, player, NO_BOSS);
        sfMusic_play(display->sounds[BG_MUSIC_WAV]);
    }
    sfSprite_setTextureRect(dungeon->display->sprite, dungeon->rect);
}

static void manage_mouse_click(display_t *display)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(display->window);
}

void event_listener(display_t *display, entity_t *player, dungeon_t *dungeon)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(display->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(display->window);
        if (event.type == sfEvtMouseButtonPressed)
            manage_mouse_click(display);
        if (event.type == sfEvtKeyPressed)
            manage_keyboard_click(display, player, dungeon);
        manage_pnj(dungeon, player, display);
    }
}
