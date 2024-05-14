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

static bool is_good_room(room_t room, const room_t directions[], status_t status)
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

static void print_top(room_t room, size_t k)
{
    if (k == 0)
        if (is_good_room(room, top_door, IS_DOOR) == true)
            printf(" ^ ");
        else
            printf("   ");
}

static void print_mid(room_t room, size_t k)
{
    if (k == 1) {
        if (is_good_room(room, left_door, IS_DOOR) == true)
            printf("<o");
        else
            printf(" o");
        if (is_good_room(room, right_door, IS_DOOR) == true)
            printf(">");
        else
            printf(" ");
    }
}

static void print_bot(room_t room, size_t k)
{
    if (k == 2)
        if (is_good_room(room, bot_door, IS_DOOR) == true)
            printf(" v ");
        else
            printf("   ");
}

static void print_ref(size_t i, size_t k)
{
    if (k == 1) {
        if (i < 10)
            printf("%ld :", i);
        else
            printf("%ld:", i);
    } else
        printf("   ");
}

void print_dungeon(room_t rooms[21][21])
{
    for (size_t i = 0; i <= 20; i++) {
        for (size_t k = 0; k <= 2; k++) {
            print_ref(i, k);
            for (size_t j = 0; j <= 20; j++) {
                print_top(rooms[i][j], k);
                print_mid(rooms[i][j], k);
                print_bot(rooms[i][j], k);
            }
            printf("\n");
        }
    }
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

static room_t get_room(status_t status[4], room_t start, room_t end)
{
    room_t room = get_random_nb(start, end);

    if (is_good_room(room, left_door, LEFT) == false) {
        return (get_room(status, start, end));
    }
    if (is_good_room(room, top_door, TOP) == false) {
        return (get_room(status, start, end));
    }
    if (is_good_room(room, right_door, RIGHT) == false) {
        return (get_room(status, start, end));
    }
    if (is_good_room(room, bot_door, BOT) == false) {
        return (get_room(status, start, end));
    }
    return room;
}

static void set_empty_map(room_t rooms[21][21])
{
    for (size_t i = 0; i <= 20; i++) {
        for (size_t j = 0; j <= 20; j++) {
            rooms[i][j] = NO_ROOM;
        }
    }
}

static bool make_a_move(room_t rooms[21][21], size_t *x, size_t *y)
{
    int nb = get_random_nb(1, 4);

    if (nb == 1 && is_good_room(rooms[*y][*x], left_door, IS_DOOR) == true && rooms[*y][*x - 1] == NO_ROOM) {
        *x -= 1;
        return true;
    }
    if (nb == 2 && is_good_room(rooms[*y][*x], top_door, IS_DOOR) == true && rooms[*y - 1][*x] == NO_ROOM) {
        *y -= 1;
        return true;
    }
    if (nb == 3 && is_good_room(rooms[*y][*x], right_door, IS_DOOR) == true && rooms[*y][*x + 1] == NO_ROOM) {
        *x += 1;
        return true;
    }
    if (nb == 4 && is_good_room(rooms[*y][*x], bot_door, IS_DOOR) == true && rooms[*y + 1][*x] == NO_ROOM) {
        *y += 1;
        return true;
    }
    return false;
}

static void where_to_go(room_t rooms[21][21], size_t *x, size_t *y)
{
    bool moved = false;

    for (size_t i = 0; moved == false; i++) {
        moved = make_a_move(rooms, x, y);
        if (i == 100) {
            rooms[*y][*x] = ROOM_ALL;
        }
    }
}

static void where_can_go(room_t rooms[21][21], size_t x, size_t y, status_t status[4])
{
    LEFT = MAY_DOOR;
    TOP = MAY_DOOR;
    RIGHT = MAY_DOOR;
    BOT = MAY_DOOR;
    if (is_good_room(rooms[y][x - 1], right_door, IS_DOOR) == true && rooms[y][x - 1] != NO_ROOM) {
        LEFT = IS_DOOR;
    }
    if (is_good_room(rooms[y - 1][x], bot_door, IS_DOOR) == true && rooms[y - 1][x] != NO_ROOM) {
        TOP = IS_DOOR;
    }
    if (is_good_room(rooms[y][x + 1], left_door, IS_DOOR) == true  && rooms[y][x + 1] != NO_ROOM) {
        RIGHT = IS_DOOR;
    }
    if (is_good_room(rooms[y + 1][x], top_door, IS_DOOR) == true && rooms[y + 1][x] != NO_ROOM) {
        BOT = IS_DOOR;
    }
    if (is_good_room(rooms[y][x - 1], right_door, NO_DOOR) == true && rooms[y][x - 1] != NO_ROOM) {
        LEFT = NO_DOOR;
    }
    if (is_good_room(rooms[y - 1][x], bot_door, NO_DOOR) == true && rooms[y - 1][x] != NO_ROOM) {
        TOP = NO_DOOR;
    }
    if (is_good_room(rooms[y][x + 1], left_door, NO_DOOR) == true && rooms[y][x + 1] != NO_ROOM) {
        RIGHT = NO_DOOR;
    }
    if (is_good_room(rooms[y + 1][x], top_door, NO_DOOR) == true && rooms[y + 1][x] != NO_ROOM) {
        BOT = NO_DOOR;
    }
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

static void end_path(room_t rooms[21][21], size_t x, size_t y, status_t status[4])
{
    LEFT = NO_DOOR;
    TOP = NO_DOOR;
    RIGHT = NO_DOOR;
    BOT = NO_DOOR;
    if (is_good_room(rooms[y][x - 1], right_door, IS_DOOR) == true && rooms[y][x - 1] != NO_ROOM) {
        LEFT = IS_DOOR;
    }
    if (is_good_room(rooms[y - 1][x], bot_door, IS_DOOR) == true && rooms[y - 1][x] != NO_ROOM) {
        TOP = IS_DOOR;
    }
    if (is_good_room(rooms[y][x + 1], left_door, IS_DOOR) == true  && rooms[y][x + 1] != NO_ROOM) {
        RIGHT = IS_DOOR;
    }
    if (is_good_room(rooms[y + 1][x], top_door, IS_DOOR) == true && rooms[y + 1][x] != NO_ROOM) {
        BOT = IS_DOOR;
    }
}

static void set_ends(room_t rooms[21][21])
{
    status_t status[4] = {NO_DOOR, NO_DOOR, NO_DOOR, NO_DOOR};

    for (size_t y = 1; y < 20; y++) {
        for (size_t x = 1; x < 20; x++) {
            if (has_a_neighboor(rooms, x, y) == true) {
                end_path(rooms, x, y, status);
                rooms[y][x] = get_room(status, NO_ROOM, ROOM_ALL);
            }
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
