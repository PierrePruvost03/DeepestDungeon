/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** statics.h
*/

#ifndef STATICS_H_
    #define STATICS_H_
    #include <SFML/Graphics.h>
    #include "entity.h"

static const sfVector2f MEMBER_POS[NB_ENTITY_SQUAD] = {
    {0, 580},
    {0, 440},
    {0, 300},
    {0, 160}
};

static const sfVector2f NAME_OFST = {10, 10};
static const sfVector2f HP_BAR_OFST = {10, 60};

#endif
