/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** free_arr.c
*/
#include <stddef.h>
#include <stdlib.h>

void free_arr(char **arr)
{
    for (int i = 0; arr[i] != NULL; ++i)
        free(arr[i]);
    free(arr);
}
