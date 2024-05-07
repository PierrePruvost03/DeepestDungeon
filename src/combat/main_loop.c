/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** main_loop.c
*/
#include "my.h"
#include "combat.h"

sfBool is_combat_start(dungeon_t *dungeon, entity_t *player)
{
    if (dungeon->maps[dungeon->id_actuall_map]->
        map[player->pos[1]][player->pos[0]] == MAP_MONSTER) {
        logs(INFO, "Combat starting...");
        return sfTrue;
    }
    return sfFalse;
}

static void set_rect_back_to_explo(combat_t *info)
{
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL)
            info->field[i]->rect = (sfIntRect){0, 0, 32, 32};
    }
}

static sfBool is_combat_finished(combat_t *info)
{
    for (int i = NB_ENTITY_SQUAD; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL && info->field[i]->status != DEAD)
            return sfFalse;
    }
    return sfTrue;
}

static void free_combat(sprite_t *backgrond, combat_t *info)
{
    sfSprite_destroy(backgrond->sprite);
    sfTexture_destroy(backgrond->texture);
    free(backgrond);
    free(info->field);
    free(info->played);
    sfClock_destroy(info->clock);
    free(info);
}

static void clock_restart(combat_t *info)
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
static void next_turn(combat_t *info)
{
    int highest_spd = 0;
    int index = 0;

    if (info->turn != -1) {
        info->played[info->turn] = PLAYED;
    }
    for (int i = 0; i < NB_ENTITY_SQUAD * 2; ++i) {
        if (info->field[i] != NULL &&
            info->field[i]->stats->SPD +
            info->field[i]->mod->SPD > highest_spd &&
            info->played[i] == WAIT) {
            index = i;
            highest_spd = info->field[i]->stats->SPD +
                info->field[i]->mod->SPD;
        }
    }
    logs(INFO, "Next turn...");
    info->turn = index;
}

void combat_loop(sfRenderWindow *window, entity_t *player)
{
    entity_t *monster = set_random_monster_squad();
    combat_t *info = set_combat(player, monster);
    sprite_t *background = set_background(info);

    logs(INFO, "Combat loop start");
    next_turn(info);
    while (sfRenderWindow_isOpen(window) &&
        is_combat_finished(info) != sfTrue) {
        combat_event_manager(window, info);
        sfRenderWindow_clear(window, sfBlack);
        clock_restart(info);
        anim_idle_field(info);
        draw_combat(window, info, background);
        sfRenderWindow_display(window);
    }
    logs(INFO, "Combat loop end");
    set_rect_back_to_explo(info);
    free_combat(background, info);
}
