/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** main_loop.c
*/
#include "my.h"
#include "combat.h"

static void set_rect_back_to_explo(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL)
            info->field[i]->rect = (sfIntRect){0, 0, 32, 32};
    }
}

static void free_combat(combat_t *info)
{
    sfSprite_destroy(info->background->sprite);
    sfTexture_destroy(info->background->texture);
    free(info->background);
    free(info->field);
    free(info->played);
    sfClock_destroy(info->clock);
    free(info);
}

void clock_restart(combat_t *info)
{
    sfTime time;
    float seconds;

    time = sfClock_getElapsedTime(info->clock);
    seconds = time.microseconds / 1000000.0;
    if (seconds > CLOCK_RESTART) {
        info->index_clock = 0;
        sfClock_restart(info->clock);
    }
}

//TEST
static entity_t *set_random_monster_squad(void)
{
    entity_t *monster = setting_entity_from_file(SQ_WARRIOR);
    int random_monster = 0;

    for (int i = 0; i < NB_ENTITY_SQUAD - 1; ++i) {
        random_monster = arc4random() % 2;
        if (random_monster != 0) {
            if (i < 2) {
                add_entity_to_squad(monster, setting_entity_from_file(SQ_ARC), i);
            } else
                add_entity_to_squad(monster, setting_entity_from_file(random_monster + 4), i);
        }
    }
    return monster;
}
//TEST FIN

void combat_loop(display_t *display, entity_t *player)
{
    entity_t *monster = set_random_monster_squad();
    combat_t *info = set_combat(player, monster);

    logs(INFO, "Combat loop start");
    next_turn(info);
    while (sfRenderWindow_isOpen(display->window) &&
        is_combat_finished(info, player) != sfTrue) {
        combat_event_manager(display, info);
        if (info->turn >= NB_ENTITY_SQUAD)
            monster_capacity_event(display, info);
        sfRenderWindow_clear(display->window, sfBlack);
        clock_restart(info);
        anim_idle_field(info);
        draw_combat(display, info);
        sfRenderWindow_display(display->window);
    }
    logs(INFO, "Combat loop end");
    set_rect_back_to_explo(info);
    free_combat(info);
}
