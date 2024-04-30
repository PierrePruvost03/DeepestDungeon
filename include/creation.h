/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** creation
*/

#ifndef CREATION_H_
    #define CREATION_H_
    #define NUMBER_ROOMS 8
    #define LEFT status[0]
    #define TOP status[1]
    #define RIGHT status[2]
    #define BOT status[3]
    
typedef enum status_e {
    NO_DOOR,
    MAY_DOOR,
    IS_DOOR
} status_t;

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
    ROOM_ALL,
    ONE_DOOR_START = ROOM_LEFT,
    ONE_DOOR_END = ROOM_BOT,
    TWO_DOOR_START = ROOM_LEFT_RIGHT,
    TWO_DOOR_END = ROOM_BOT_LEFT,
    THREE_DOOR_START = ROOM_LEFT_TOP_RIGHT,
    THREE_DOOR_END = ROOM_BOT_LEFT_TOP
} room_t;

static const room_t left_door[] = {
    ROOM_LEFT,
    ROOM_LEFT_RIGHT,
    ROOM_LEFT_TOP,
    ROOM_BOT_LEFT,
    ROOM_LEFT_TOP_RIGHT,
    ROOM_RIGHT_BOT_LEFT,
    ROOM_BOT_LEFT_TOP,
    ROOM_ALL
};

static const room_t top_door[] = {
    ROOM_TOP,
    ROOM_TOP_BOT,
    ROOM_TOP_RIGHT,
    ROOM_LEFT_TOP,
    ROOM_LEFT_TOP_RIGHT,
    ROOM_TOP_RIGHT_BOT,
    ROOM_BOT_LEFT_TOP,
    ROOM_ALL
};

static const room_t bot_door[] = {
    ROOM_BOT,
    ROOM_BOT_LEFT,
    ROOM_RIGHT_BOT,
    ROOM_BOT_LEFT,
    ROOM_TOP_RIGHT_BOT,
    ROOM_RIGHT_BOT_LEFT,
    ROOM_BOT_LEFT_TOP,
    ROOM_ALL
};

static const room_t right_door[] = {
    ROOM_RIGHT,
    ROOM_LEFT_RIGHT,
    ROOM_TOP_RIGHT,
    ROOM_RIGHT_BOT,
    ROOM_LEFT_TOP_RIGHT,
    ROOM_TOP_RIGHT_BOT,
    ROOM_RIGHT_BOT_LEFT,
    ROOM_ALL
};

#endif /* !CREATION_H_ */
