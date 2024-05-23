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
    {40, 675},
    {40, 537},
    {40, 399},
    {40, 261}
};

static const sfVector2f NAME_OFST = {20, 20};
static const sfVector2f HP_BAR_OFST = {20, 80};

static const sfVector2f USE_POS = {1350, 920};
static const sfVector2f REM_POS = {1600, 920};

static const sfVector2f HP_POS = {50, 830};
static const sfVector2f ATK_POS = {250, 830};
static const sfVector2f SPD_POS = {50, 870};
static const sfVector2f PREC_POS = {250, 870};
static const sfVector2f CRIT_POS = {50, 910};
static const sfVector2f PROT_POS = {250, 910};


int confirmation(display_t *display, entity_t *player, int *selection);
int drag_n_drop_member(display_t *display, entity_t *player, int *selection,
    int index_click);

#endif
