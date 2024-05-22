/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** statics.h
*/

#ifndef INVENTORY_H_
    #define INVENTORY_H_
    #include <SFML/Graphics.h>
    #include "entity.h"

static const sfVector2f MEMBER_POS[NB_ENTITY_SQUAD] = {
    {0, 580},
    {0, 440},
    {0, 300},
    {0, 160}
};

static const sfVector2f NAME_OFST = {20, 30};
static const sfVector2f HP_BAR_OFST = {20, 90};

static const sfVector2f USE_POS = {1350, 920};
static const sfVector2f REM_POS = {1600, 920};

#endif
