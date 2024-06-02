/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** clock_time.c
*/

#include "SFML/System.h"

sfBool time_elapse(sfClock *clock, double check_time)
{
    sfTime time = sfClock_getElapsedTime(clock);
    double seconds = time.microseconds / 1000000.0;

    if (seconds < check_time)
        return sfTrue;
    return sfFalse;
}
