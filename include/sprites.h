/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** sprites.h
*/

#ifndef SPRITES_H_
    #define SPRITES_H_
    #include <SFML/Graphics.h>

sfIntRect get_rect(int index, int offset);

typedef struct sprite_s {
    sfSprite *sprite;
    sfTexture *texture;
} sprite_t;

//ENUMS
// sprites
enum sprites {
    TEST_BACKGROUND = 0,
    TEST_MENU = 1,
    CROSS = 2,
    COVER = 3,
    TURN_CHOOSE = 4,
};

//Images paths
static const char *IMG_PATH[] = {
    "assets/test_background.jpg",
    "assets/menu_param.png",
    "assets/Cross.png",
    "assets/cover.png",
    "assets/combat/turn_selector.png"
};

static const int SIZE_TAB = sizeof(IMG_PATH) / sizeof(char *);

//Image real size
//fill with real .png/.jpg image size {x, y}
static const int IMG_SIZE[][3] = {
    {1920, 1080},
    {1920, 1317},
    {50, 50},
    {1920, 1080},
    {78, 12}
};

//Image desired size
//fill with the targeted size you want for the sprite {x, y}
static const sfVector2f RESIZE[] = {
    {1920, 1080},
    {1371, 941},
    {50, 50},
    {1920, 1080},
    {78, 12}
};

//sprite position
static const sfVector2f POSITION[] = {
    {0, 0},
    {274, 45},
    {1500, 120},
    {0, 0},
    {0, 0}
};

#endif
