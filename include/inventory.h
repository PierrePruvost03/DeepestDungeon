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

    #define NAME_SIZE 40
    #define STATS_SIZE 25
    #define STATS_LITTLE_SIZE 20
    #define DESC_SIZE 30

static const sfColor BUFF_COLOR = {150, 0, 0, 255};

static const sfVector2f MEMBER_SIZE = {460, 111};

static const sfVector2f NAME_OFST = {20, 20};
static const sfVector2f HP_BAR_OFST = {20, 70};
static const sfVector2f XP_BAR_OFST = {20, 87};
static const sfVector2f HP_OFST = {280, 65};
static const sfVector2f LVL_OFST = {340, 20};
static const sfVector2f XP_OFST = {280, 85};
static const sfVector2f ITEM_OFST = {425, 80};

static const sfVector2f USE_POS = {1350, 920};
static const sfVector2f REM_POS = {1600, 920};

static const sfVector2f NAME_POS = {643, 410};
static const sfVector2f DESCRIPTION_POS = {643, 480};

static const sfVector2f HP_POS = {50, 830};
static const sfVector2f ATK_POS = {250, 830};
static const sfVector2f SPD_POS = {50, 870};
static const sfVector2f PREC_POS = {250, 870};
static const sfVector2f CRIT_POS = {50, 910};
static const sfVector2f PROT_POS = {250, 910};

static const sfVector2f BUFF_MSG = {50, 800};
static const sfVector2f HP_BUFF_POS = {50, 850};
static const sfVector2f ATK_BUFF_POS = {250, 850};
static const sfVector2f SPD_BUFF_POS = {50, 890};
static const sfVector2f PREC_BUFF_POS = {250, 890};
static const sfVector2f CRIT_BUFF_POS = {50, 930};
static const sfVector2f PROT_BUFF_POS = {250, 930};

static const sfVector2f ITEM_HP_POS = {693, 830};
static const sfVector2f ITEM_ATK_POS = {900, 830};
static const sfVector2f ITEM_SPD_POS = {693, 870};
static const sfVector2f ITEM_PREC_POS = {900, 870};
static const sfVector2f ITEM_CRIT_POS = {693, 910};
static const sfVector2f ITEM_PROT_POS = {900, 910};

int confirmation(display_t *display, entity_t *player, int *selection);

int drag_n_drop_member(display_t *display, entity_t *player, int *selection,
    int index_click);
int drag_n_drop_item(display_t *display, entity_t *player, int *selection,
    int id);
int drag_n_drop_eq_item(display_t *display, entity_t *player, int *selection,
    int id);

void display_squad(sfRenderWindow *window, sprite_t *sprites,
    entity_t *player, sfText *text);

bool manage_item(display_t *display, entity_t *player,
    int *selection, sfVector2i pos);
bool is_on_item(int nb, sfVector2i pos);
bool manage_click_items(display_t *display, entity_t *player,
    int *selection, sfVector2i pos);
void manage_eq_item_hover(display_t *display, entity_t *player,
    int nb, sfVector2i pos);
bool manage_click_members(display_t *display, entity_t *player,
    int *selection, sfVector2i pos);

#endif
