/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** combat_arrival.c
*/

#include "combat.h"

static void close_event(sfRenderWindow *window, sfEvent event)
{
    while (sfRenderWindow_pollEvent(window, &event))
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(window);
}

void combat_arrival(combat_t *info, display_t *display)
{
    sfClock *clock = sfClock_create();
    sfTime time;
    float seconds = 0;
    sfEvent event;

    sfMusic_play(display->sounds[COMBAT_MUSIC_WAV]);
    sfMusic_setPlayingOffset(display->sounds[COMBAT_MUSIC_WAV], (sfTime){0});
    sfMusic_setLoop(display->sounds[COMBAT_MUSIC_WAV], sfTrue);
    while (sfRenderWindow_isOpen(display->window) && seconds < 1.5) {
        time = sfClock_getElapsedTime(clock);
        seconds = time.microseconds / 1000000.0;
        close_event(display->window, event);
        sfRenderWindow_clear(display->window, sfBlack);
        clock_restart(info);
        anim_idle_field(info);
        sfRenderWindow_drawSprite(display->window,
            info->background->sprite, NULL);
        draw_filed_entity(display->window, info);
        sfRenderWindow_display(display->window);
    }
    sfClock_destroy(clock);
}
