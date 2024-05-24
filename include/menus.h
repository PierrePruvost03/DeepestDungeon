/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** statics.h
*/

#ifndef MENUS_H_
    #define MENUS_H_
    #include <SFML/Graphics.h>

    #define NB_HEROES 3

static const sfVector2f SELECTOR_POS = {0, 250};
static const sfVector2f SELECTOR_OFST = {640, 0};

    #define HERO_HEIGHT 700

enum menus_sprites {
    HEROES_BCKG = 0,
    SELECT = 1,
};

//Images paths
static const char *MENU_IMG_PATH[] = {
    "assets/menus/heroes/back_selection.png",
    "assets/menus/heroes/select.png"
};

static const int NB_MENU_IMG = sizeof(MENU_IMG_PATH) / sizeof(char *);

//Image real size
//fill with real .png/.jpg image size {x, y}
static const sfVector2f MENU_IMG_SIZE[] = {
    {1920, 1080},
    {392, 62}
};

//Image desired size
//fill with the targeted size you want for the sprite {x, y}
static const sfVector2f MENU_IMG_RESIZE[] = {
    {1920, 1080},
    {392, 62}
};

//sprite position
static const sfVector2f MENU_IMG_POSITION[] = {
    {0, 0},
    {-1000, -1000}
};

#endif
