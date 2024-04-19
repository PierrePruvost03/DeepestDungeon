/*
** EPITECH PROJECT, 2024
** paint
** File description:
** statics.h
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>

#ifndef SPRITES_H_
    #define SPRITES_H_

typedef struct sprite_s {
    sfSprite *sprite;
    sfTexture *texture;
} sprite_t;

//ENUMS
// sprites
enum sprites {
    TEST_BACKGROUND = 0,
};

//Images paths
static const char *IMG_PATH[] = {
    "assets/test_background.jpg"
};

static const int SIZE_TAB = sizeof(IMG_PATH) / sizeof(char *);

//Image real size
//fill with real .png/.jpg image size {x, y}
static const int IMG_SIZE[][3] = {
    {1920, 1080}
};

//Image desired size
//fill with the targeted size you want for the sprite {x, y}
static const sfVector2f RESIZE[] = {
    {1920, 1080}
};

//sprite position
static const sfVector2f POSITION[] = {
    {0, 0}
};

#endif
