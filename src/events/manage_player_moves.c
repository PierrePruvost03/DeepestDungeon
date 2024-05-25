/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** manane player moving
*/

#include "game.h"
#include "combat.h"

static void set_rect_entity(entity_t *player)
{
    player->rect = (sfIntRect){16, 32, 32, 32};
    sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
        player->rect);
    if (player->orientation == LEFT)
        player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
            ENTITY_EXPLO_SPRITE_FILEPATH[ID_RUN_LEFT + player->id], NULL);
    else
        player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
        ENTITY_EXPLO_SPRITE_FILEPATH[ID_RUN_RIGHT + player->id], NULL);  
    sfSprite_setTexture(player->display[EXPLO_STATE]->sprite,
        player->display[EXPLO_STATE]->texture, sfTrue);
}

void move_sprites_map(sprite_t *map, double x, double y)
{
    sfVector2f pos;

    for (int i = 0; i < SIZE_MAP * SIZE_MAP; ++i) {
        pos = sfSprite_getPosition(map[i].sprite);
        sfSprite_setPosition(map[i].sprite,
            (sfVector2f){x * MAP_SQUARE + pos.x, y * MAP_SQUARE + pos.y});
    }
}

static void actu_rect_dungeon(dungeon_t *dungeon, entity_t *entity, int i)
{
    if (entity->movement == RIGHT)
        move_sprites_map(dungeon->display, -0.2, 0);
    if (entity->movement == LEFT)
        move_sprites_map(dungeon->display, 0.2, 0);
    if (entity->movement == UP)
        move_sprites_map(dungeon->display, 0, 0.2);
    if (entity->movement == DOWN)
        move_sprites_map(dungeon->display, 0, -0.2);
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

static sfBool can_move_here(char c)
{
    if (c == ' ' || c == 'D')
        return sfTrue;
    return sfFalse;
}

static void up_down(entity_t *p, display_t *display, dungeon_t *dungeon)
{
    maps_t map = ACTUAL_MAP;

    if (sfKeyboard_isKeyPressed(sfKeyZ)) {
        if (p->pos[1] > 0 && can_move_here(map.char_map[p->pos[1] - 1][p->pos[0]]) == sfTrue) {
            p->pos[1] -= 1;
            p->movement = UP;
            run_rect_sprite(p, display, dungeon);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyS)) {
        if (p->pos[1] < 19 && can_move_here(map.char_map[p->pos[1] + 1][p->pos[0]]) == sfTrue) {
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
        if (p->pos[0] > 0 && can_move_here(map.char_map[p->pos[1]][p->pos[0] - 1]) == sfTrue) {
            p->pos[0] -= 1;
            p->orientation = LEFT;
            p->movement = LEFT;
            run_rect_sprite(p, display, dungeon);
        }
    }
    if (sfKeyboard_isKeyPressed(sfKeyD)) {
        if (p->pos[0] < 19 && can_move_here(map.char_map[p->pos[1]][p->pos[0] + 1]) == sfTrue) {
            p->pos[0] += 1;
            p->orientation = RIGHT;
            p->movement = RIGHT;
            run_rect_sprite(p, display, dungeon);
        }
    }
}

void move_key(entity_t *player, display_t *display, dungeon_t *dungeon)
{
    up_down(player, display, dungeon);
    r_left(player, display, dungeon);
    if (player->orientation == LEFT)
        player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
            ENTITY_EXPLO_SPRITE_FILEPATH[ID_IDLE_LEFT + player->id], NULL);
    else
        player->display[EXPLO_STATE]->texture = sfTexture_createFromFile(
            ENTITY_EXPLO_SPRITE_FILEPATH[ID_IDLE_RIGHT + player->id], NULL);
    sfSprite_setTexture(player->display[EXPLO_STATE]->sprite,
        player->display[EXPLO_STATE]->texture, sfTrue);
    player->rect = (sfIntRect){0, 0, 32, 32};
    sfSprite_setTextureRect(player->display[EXPLO_STATE]->sprite,
        player->rect);
}