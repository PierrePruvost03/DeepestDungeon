/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** creation
*/

#ifndef CREATION_H_
#define CREATION_H_

typedef enum room_e {
    NO_ROOM,
    ROOM_LEFT,
    ROOM_TOP,
    ROOM_RIGHT,
    ROOM_BOT,
    ROOM_LEFT_RIGHT,
    ROOM_TOP_BOT,
    ROOM_LEFT_TOP,
    ROOM_TOP_RIGHT,
    ROOM_RIGHT_BOT,
    ROOM_BOT_LEFT,
    ROOM_LEFT_TOP_RIGHT,
    ROOM_TOP_RIGHT_BOT,
    ROOM_RIGHT_BOT_LEFT,
    ROOM_BOT_LEFT_TOP,
    ROOM_ALL
} room_t;

#endif /* !CREATION_H_ */
