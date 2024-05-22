/*
** EPITECH PROJECT, 2024
** create_dungeons
** File description:
** functions to create the whole dungeon
*/

#include <stdio.h>
#include "../../include/creation.h"
#include <stdbool.h>
#include <stdlib.h>

void print_dungeon(room_t rooms[21][21]);

bool is_good_room(room_t room, const room_t directions[], status_t status)
{
    for (size_t i = 0; status == NO_DOOR && i < NUMBER_ROOMS; i++)
        if (room == directions[i]) {
            return false;
        }
    for (size_t i = 0; status == IS_DOOR && i < NUMBER_ROOMS; i++)
        if (room == directions[i]) {
            return true;
        }
    if (status == IS_DOOR) {
        return false;
    }
    return true;
}

static int get_random_nb(int n, int m)
{
    int random_nb = 0;

    if (m < n)
        return -1;
    random_nb = arc4random() % (m - n + 1);
    random_nb += n;
    return random_nb;
}

static void set_empty_map(room_t rooms[21][21])
{
    for (size_t i = 0; i <= 20; i++) {
        for (size_t j = 0; j <= 20; j++) {
            rooms[i][j] = NO_ROOM;
        }
    }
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

static bool make_a_good_move(room_t rooms[21][21], size_t *x,
    size_t *y, int nb)
{
    if (nb == 3 && is_good_room(rooms[*y][*x], right_door, IS_DOOR) == true &&
        rooms[*y][*x + 1] == NO_ROOM) {
        *x += 1;
        return true;
    }
    if (nb == 4 && is_good_room(rooms[*y][*x], bot_door, IS_DOOR) == true &&
        rooms[*y + 1][*x] == NO_ROOM) {
        *y += 1;
        return true;
    }
    return false;
}

static bool make_a_bad_move(room_t rooms[21][21], size_t *x,
    size_t *y, int nb)
{
    if (nb == 1 && is_good_room(rooms[*y][*x], left_door, IS_DOOR) == true &&
        rooms[*y][*x - 1] == NO_ROOM) {
        *x -= 1;
        return true;
    }
    if (nb == 2 && is_good_room(rooms[*y][*x], top_door, IS_DOOR) == true &&
        rooms[*y - 1][*x] == NO_ROOM) {
        *y -= 1;
        return true;
    }
    return false;
}

static void where_to_go(room_t rooms[21][21], size_t *x, size_t *y)
{
    bool moved = false;
    int nb = 0;

    for (size_t i = 0; moved == false; i++) {
        nb = get_random_nb(1, 4);
        moved = make_a_bad_move(rooms, x, y, nb);
        if (moved == false)
            moved = make_a_good_move(rooms, x, y, nb);
        if (i == 100) {
            rooms[*y][*x] = ROOM_ALL;
        }
    }
}

static void where_can_go(room_t rooms[21][21], size_t x,
    size_t y, status_t status[4])
{
    LEFT = MAY_DOOR;
    TOP = MAY_DOOR;
    RIGHT = MAY_DOOR;
    BOT = MAY_DOOR;
    if (is_good_room(rooms[y][x - 1], right_door, IS_DOOR) == true &&
        rooms[y][x - 1] != NO_ROOM)
        LEFT = IS_DOOR;
    if (is_good_room(rooms[y - 1][x], bot_door, IS_DOOR) == true &&
        rooms[y - 1][x] != NO_ROOM)
        TOP = IS_DOOR;
    if (is_good_room(rooms[y][x + 1], left_door, IS_DOOR) == true &&
        rooms[y][x + 1] != NO_ROOM)
        RIGHT = IS_DOOR;
    if (is_good_room(rooms[y + 1][x], top_door, IS_DOOR) == true &&
        rooms[y + 1][x] != NO_ROOM)
        BOT = IS_DOOR;
}

static void where_can_not_go(room_t rooms[21][21], size_t x,
    size_t y, status_t status[4])
{
    if (is_good_room(rooms[y][x - 1], right_door, NO_DOOR) == true &&
        rooms[y][x - 1] != NO_ROOM)
        LEFT = NO_DOOR;
    if (is_good_room(rooms[y - 1][x], bot_door, NO_DOOR) == true &&
        rooms[y - 1][x] != NO_ROOM)
        TOP = NO_DOOR;
    if (is_good_room(rooms[y][x + 1], left_door, NO_DOOR) == true &&
        rooms[y][x + 1] != NO_ROOM)
        RIGHT = NO_DOOR;
    if (is_good_room(rooms[y + 1][x], top_door, NO_DOOR) == true &&
        rooms[y + 1][x] != NO_ROOM)
        BOT = NO_DOOR;
}

static void set_rooms(room_t rooms[21][21])
{
    status_t status[4] = {MAY_DOOR, MAY_DOOR, MAY_DOOR, MAY_DOOR};
    size_t x = 10;
    size_t y = 10;

    rooms[y][x] = get_room(status, ONE_DOOR_START, ONE_DOOR_END);
    for (size_t count_rooms = 0; count_rooms < 8; count_rooms++) {
        where_to_go(rooms, &x, &y);
        where_can_go(rooms, x, y, status);
        where_can_not_go(rooms, x, y, status);
        rooms[y][x] = get_room(status, TWO_DOOR_START, THREE_DOOR_END);
    }
}

static bool has_a_neighboor(room_t rooms[21][21], size_t x, size_t y)
{
    if (rooms[y][x - 1] != NO_ROOM)
        return true;
    if (rooms[y - 1][x] != NO_ROOM)
        return true;
    if (rooms[y][x + 1] != NO_ROOM)
        return true;
    if (rooms[y + 1][x] != NO_ROOM)
        return true;
    return false;
}

static void end_path(room_t rooms[21][21], size_t x,
    size_t y, status_t status[4])
{
    LEFT = NO_DOOR;
    TOP = NO_DOOR;
    RIGHT = NO_DOOR;
    BOT = NO_DOOR;
    if (is_good_room(rooms[y][x - 1], right_door, IS_DOOR) == true &&
        rooms[y][x - 1] != NO_ROOM)
        LEFT = IS_DOOR;
    if (is_good_room(rooms[y - 1][x], bot_door, IS_DOOR) == true &&
        rooms[y - 1][x] != NO_ROOM)
        TOP = IS_DOOR;
    if (is_good_room(rooms[y][x + 1], left_door, IS_DOOR) == true &&
        rooms[y][x + 1] != NO_ROOM)
        RIGHT = IS_DOOR;
    if (is_good_room(rooms[y + 1][x], top_door, IS_DOOR) == true &&
        rooms[y + 1][x] != NO_ROOM)
        BOT = IS_DOOR;
}

static void end_room(room_t rooms[21][21], size_t x, size_t y,
    status_t status[4])
{
    if (has_a_neighboor(rooms, x, y) == true) {
        end_path(rooms, x, y, status);
        rooms[y][x] = get_room(status, NO_ROOM, ROOM_ALL);
    }
}

static void set_ends(room_t rooms[21][21])
{
    status_t status[4] = {NO_DOOR, NO_DOOR, NO_DOOR, NO_DOOR};

    for (size_t y = 1; y < 20; y++) {
        for (size_t x = 1; x < 20; x++) {
            end_room(rooms, x, y, status);
        }
    }
}

static void algo(void)
{
    room_t rooms[21][21];

    set_empty_map(rooms);
    set_rooms(rooms);
    set_ends(rooms);
    print_dungeon(rooms);
}

int main(void)
{
    algo();
    return 0;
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
