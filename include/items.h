/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** statics.h
*/

#ifndef ITEMS_H_
    #define ITEMS_H_
    #include "entity.h"
    #include "sprites.h"

    #define NB_ITEMS 12
    #define ACTIVE 1
    #define PASSIVE 2

static const int ITEM_SPRITE[NB_ITEMS] = {
    BLACK_BOOK,
    BLUE_RELIC,
    BROWN_BOOK,
    GOLD_RELIC,
    GREEN_POTION,
    LETTER,
    MEDAL,
    RED_BOOK,
    RED_POTION,
    SHIELD,
    STONE,
    TROPHY
};

static const char *ITEM_NAME[NB_ITEMS] = {
    "Black Book",
    "Blue Relic",
    "Brown Book",
    "Gold Relic",
    "Green Potion",
    "Letter",
    "Medal",
    "Red Book",
    "Red Potion",
    "Shield",
    "Stone",
    "Trophy"
};

static const char *ITEM_DESCRIPTION[NB_ITEMS] = {
    "Description of the Black Book",
    "Description of the Blue Relic",
    "Description of the Brown Book",
    "Description of the Gold Relic",
    "Description of the Green Potion",
    "Description of the Letter",
    "Description of the Medal",
    "Description of the Red Book",
    "Description of the Red Potion",
    "Description of the Shield",
    "Description of the Stone",
    "Description of the Trophy"
};

static const stats_t ITEM_STATS[NB_ITEMS] = {
    {2, -10, 0, 0, 5, 0}, //Black Book
    {0, 5, 0, 0, 0, 5}, //Blue Relic
    {0, 0, 0, 0, 0, 0}, //Brown Book
    {0, 0, 0, 0, 7, 0}, //Gold Relic
    {0, 0, 2, 0, 0, 0}, //Green Potion
    {0, 0, 0, 0, 0, 0}, //Letter
    {0, 0, 0, 0, 10, 0}, //Medal
    {0, 10, 0, 0, -5, 0}, //Red Book
    {0, 6, 0, 0, 0, 0}, //Red Potion
    {0, 0, -1, 0, 0, 20}, //Shield
    {-2, 30, -1, -20, 0, 30}, //Stone
    {0, 0, 0, 5, 5, -10} //Trophy
};

static const int ITEM_USE[NB_ITEMS] = {
    PASSIVE, //Black Book
    ACTIVE, //Blue Relic
    PASSIVE, //Brown Book
    ACTIVE, //Gold Relic
    ACTIVE, //Green Potion
    PASSIVE, //Letter
    PASSIVE, //Medal
    PASSIVE, //Red Book
    ACTIVE, //Red Potion
    PASSIVE, //Shield
    ACTIVE, //Stone
    PASSIVE //Trophy
};

#endif
