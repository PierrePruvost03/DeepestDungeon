/*
** EPITECH PROJECT, 2024
** create_dungeons
** File description:
** functions to create the whole dungeon
*/

#include <stdio.h>
#include "../include/creation.h"
#include <stdbool.h>
#include <stdlib.h>

static bool is_good_room(room_t room, const room_t directions[], status_t status)
{
    for (size_t i = 0; status == NO_DOOR && directions[i] != NUMBER_ROOMS; i++)
        if (room == directions[i])
            return false;
    for (size_t i = 0; status == IS_DOOR && directions[i] != NUMBER_ROOMS; i++)
        if (room == directions[i])
            return true;
    if (status == IS_DOOR)
        return false;
    return true;
    
}

static int get_random_nb(int n, int m)
{
    int random_nb = 0;

    if (m <= n)
        return -1;
    random_nb = arc4random() % (m - n + 1);
    random_nb += n;
    printf("random_room: %d\n", random_nb);
    return random_nb;
}

static room_t get_room(status_t status[4], room_t start, room_t end)
{
    room_t room = get_random_nb(start, end);

    if (is_good_room(room, left_door, LEFT) == false)
        return (get_room(status, start, end));
    if (is_good_room(room, top_door, TOP) == false)
        return (get_room(status, start, end));
    if (is_good_room(room, right_door, RIGHT) == false)
        return (get_room(status, start, end));
    if (is_good_room(room, bot_door, BOT) == false)
        return (get_room(status, start, end));
    return room;
}

static void set_empty_map(room_t rooms[21][21])
{
    status_t status[4] = {MAY_DOOR, MAY_DOOR, MAY_DOOR, MAY_DOOR};

    for (size_t i = 0; i <= 20; i++) {
        for (size_t j = 0; j <= 20; j++) {
            rooms[i][j] = get_room(status, NO_ROOM, ROOM_ALL);
        }
    }
}

static void set_rooms(room_t rooms[21][21])
{
    rooms[10][10] = get_random_nb(ONE_DOOR_START, ONE_DOOR_END);

}

static void algo(void)
{
    room_t rooms[21][21];

    set_empty_map(rooms);
    set_rooms(rooms);
    for (size_t i = 0; i <= 20; i++) {
        for (size_t j = 0; j <= 20; j++) {
            printf("|%d", rooms[i][j]);
            if (rooms[i][j] < 10)
                printf(" ");
        }
        printf("|\n");
    }
}

void main(void)
{
    algo();

}

/*dungeon_t *create_dungeon(void)
{
    dungeon_t *dungeon = malloc(sizeof(dungeon_t));
    char **dungeon_map = malloc(sizeof(char *) * 22);
    int **tab_rooms = malloc(sizeof(int *) * 17);

    if (dungeon_map == NULL || dungeon == NULL || tab_rooms == NULL)
        return NULL;
    set_tab_rooms(tab_rooms);
    set_empty_map(dungeon_map);
    algo(dungeon_map);
}*/
