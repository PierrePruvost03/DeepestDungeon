/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** stun_skip_anim.c
*/

#include "combat.h"
#include "my.h"

static void close_event(sfRenderWindow *window, sfEvent event)
{
    while (sfRenderWindow_pollEvent(window, &event))
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
}

static void destroy_sprite_effect(sprite_t sp_effect)
{
    sfSprite_destroy(sp_effect.sprite);
    sfTexture_destroy(sp_effect.texture);
}

static sprite_t set_effect_sprite(int effect, entity_t *entity)
{
    sprite_t sp_effect = {0};
    sfVector2f pos = sfSprite_getPosition(entity->display[COMBAT_STATE]->sprite);

    sp_effect.sprite = sfSprite_create();
    sp_effect.texture = sfTexture_createFromFile(EFFECT_FILEPATH[effect],
        NULL);
    sfSprite_setTexture(sp_effect.sprite, sp_effect.texture, sfTrue);
    sfSprite_setPosition(sp_effect.sprite, pos);
    return sp_effect;
}

static sfIntRect set_rect_effect(sprite_t sp_effect, sfIntRect rect,
    combat_t *info, int effect)
{
    rect.left += SIZEOF_EFFECT[effect];
    if (rect.left > SIZEOF_EFFECT[effect] * NB_IMAGES_EFFECT[effect].x) {
        rect.top += SIZEOF_EFFECT[effect];
        rect.left = 0;
    }
    if (rect.top > SIZEOF_EFFECT[effect] * NB_IMAGES_EFFECT[effect].y) {
        rect.left = 0;
        rect.top = 0;
    }
    sfSprite_setTextureRect(sp_effect.sprite, rect);
    return rect;
}

static sfBool is_move_rect(my_clock_t *clock)
{
    sfBool result = sfFalse;

    if (time_elapsed(clock->time, clock->index * ANIMATION_SPEED) == sfTrue)
        result = sfTrue;
    clock->index += 1;
    return result;
}

static void display_effect_animation(display_t *display, combat_t *info,
    int effect)
{
    my_clock_t *clock = set_clock();
    sfEvent event;
    sprite_t sp_effect = set_effect_sprite(effect, info->field[info->turn]);
    sfIntRect rect = {0, 0, SIZEOF_EFFECT[effect], SIZEOF_EFFECT[effect]};

    do_effect_by_type(info, effect);
    while (sfRenderWindow_isOpen(display->window) &&
        time_elapsed(clock->time, 1.2) == sfTrue) {
        close_event(display->window, event);
        clock_restart(info);
        anim_idle_field(info);
        draw_combat(display, info);
        if (is_move_rect(clock) == sfTrue)
            rect = set_rect_effect(sp_effect, rect, info, effect);
        sfRenderWindow_drawSprite(display->window, sp_effect.sprite, NULL);
        sfRenderWindow_display(display->window);
    }
    destory_clock(clock);
    destroy_sprite_effect(sp_effect);
}

void effect_manage(display_t *display, combat_t *info)
{
    if (info->field[info->turn]->effects.bleed[NB_TURN_EFFECT] > 0) {
        change_sprite_action(info->field[info->turn], HURT);
        display_effect_animation(display, info, BLEED_EFFECT);
    }
    if (info->field[info->turn]->effects.burn[NB_TURN_EFFECT] > 0) {
        change_sprite_action(info->field[info->turn], HURT);
        display_effect_animation(display, info, BURN_EFFECT);
    }
    if (info->field[info->turn]->effects.stun[NB_TURN_EFFECT] == -1)
        info->field[info->turn]->effects.stun[NB_TURN_EFFECT] == 0;
    if (info->field[info->turn]->effects.stun[NB_TURN_EFFECT] > 0) {
        display_effect_animation(display, info, STUN_EFFECT);
        next_turn(info);
    }
}
