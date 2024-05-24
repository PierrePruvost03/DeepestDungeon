/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** sprites.h
*/

#ifndef SPRITES_H_
    #define SPRITES_H_
    #include <SFML/Graphics.h>

typedef struct sprite_s {
    sfSprite *sprite;
    sfTexture *texture;
} sprite_t;

sprite_t *init_spritesarray(void);
void destroy_sprites(sprite_t *sprites);
sfIntRect get_rect(int index, int offset);

//ENUMS
// sprites
enum sprites {
    BACKGROUND = 0,
    TEST_MENU = 1,
    CROSS = 2,
    COVER = 3,
    TURN_CHOOSE = 4,
    SELECT_BUFF = 5,
    SELECT_DMG = 6,
    BLACK_BOOK = 7,
    BLUE_RELIC = 8,
    BROWN_BOOK = 9,
    GOLD_RELIC = 10,
    GREEN_POTION = 11,
    LETTER = 12,
    MEDAL = 13,
    RED_BOOK = 14,
    RED_POTION = 15,
    SHIELD = 16,
    STONE = 17,
    TROPHY = 18,
    INVENTORY = 19,
    MEMBER_ICON = 20,
    REM_BUTTON = 21,
    RED_BAR = 22,
    GREEN_BAR = 23,
    HP_BAR_1 = 24,
    CONFIRM_POPUP = 25,
    PROCEED = 26,
    CANCEL = 27,
    REMOVE_MEMBER = 28,
    BUT_ATTACK = 29,
    BUT_HEALTH = 30,
    BUT_SPEED = 31,
    BUT_PRECISION = 32,
    BUT_CRITIC = 33,
    UP_POPUP = 34,
    HOVER_MEMBER = 35,
    MEMBER_DRAG = 36,
    BLUE_BAR = 37,
    GREY_BAR = 38,
    ITEM_HINT = 39,
    UPGRADE_HINT = 40,
};

//Images paths
static const char *IMG_PATH[] = {
    "assets/combat_bg.jpg",
    "assets/menu_param.png",
    "assets/Cross.png",
    "assets/cover.png",
    "assets/combat/turn_selector.png",
    "assets/combat/select_buff.png",
    "assets/combat/select_dmg.png",
    "assets/inventory/items/black_book.png",
    "assets/inventory/items/blue_relic.png",
    "assets/inventory/items/brown_book.png",
    "assets/inventory/items/gold_relic.png",
    "assets/inventory/items/green_potion.png",
    "assets/inventory/items/letter.png",
    "assets/inventory/items/medal.png",
    "assets/inventory/items/red_book.png",
    "assets/inventory/items/red_potion.png",
    "assets/inventory/items/shield.png",
    "assets/inventory/items/stone.png",
    "assets/inventory/items/trophy.png",
    "assets/inventory/inventory_background.png",
    "assets/inventory/member_icon.png",
    "assets/inventory/remove_button.png",
    "assets/inventory/red_hp.png",
    "assets/inventory/green_hp.png",
    "assets/combat/HP_bar1.png",
    "assets/inventory/popup_confirmation.png",
    "assets/inventory/proceed.png",
    "assets/inventory/cancel.png",
    "assets/inventory/remove_member.png",
    "assets/popups/up_attack.png",
    "assets/popups/up_health.png",
    "assets/popups/up_speed.png",
    "assets/popups/up_precision.png",
    "assets/popups/up_critic.png",
    "assets/popups/upgrade_popup.png",
    "assets/inventory/member_place.png",
    "assets/inventory/drag_n_drop.png",
    "assets/inventory/blue_bar.png",
    "assets/inventory/grey_bar.png",
    "assets/inventory/item_hint.png",
    "assets/popups/upgrade_hint.png"
};

static const int SIZE_TAB = sizeof(IMG_PATH) / sizeof(char *);

//Image real size
//fill with real .png/.jpg image size {x, y}
static const sfVector2f IMG_SIZE[] = {
    {736, 276},
    {1920, 1080},
    {50, 50},
    {1920, 1080},
    {78, 12},
    {26, 6},
    {26, 6},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {50, 50},
    {1920, 1080},
    {460, 111},
    {200, 80},
    {300, 12},
    {300, 12},
    {9, 64},
    {900, 507},
    {200, 80},
    {200, 80},
    {80, 80}, // remove member
    {210, 80},
    {210, 80},
    {210, 80},
    {210, 80},
    {210, 80},
    {900, 506},
    {460, 111},
    {460, 111},
    {300, 12},
    {300, 12},
    {50, 50},
    {90, 30}
};

//Image desired size
//fill with the targeted size you want for the sprite {x, y}
static const sfVector2f RESIZE[] = {
    {1920, 1080},
    {1920, 1080},
    {50, 50},
    {1920, 1080},
    {110, 28},
    {130, 20},
    {130, 20},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {100, 100},
    {1920, 1080},
    {460, 111},
    {200, 80},
    {300, 12},
    {300, 12},
    {9, 64},
    {900, 507},
    {200, 80},
    {200, 80},
    {80, 80}, //remove member
    {210, 80},
    {210, 80},
    {210, 80},
    {210, 80},
    {210, 80},
    {900, 506},
    {460, 111},
    {460, 111},
    {300, 12},
    {300, 12},
    {50, 50},
    {90, 30}
};

//sprite position
static const sfVector2f POSITION[] = {
    {0, 0},
    {0, 0},
    {1820, 50},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {1320, 850},
    {1600, 850},
    {-1000, -1000},
    {0, 0},
    {0, 0},
    {510, 280},
    {660, 650},
    {1000, 650},
    {400, 900}, //remove member
    {610, 491},
    {855, 491},
    {1100, 491},
    {734, 606},
    {976, 606},
    {510, 287},
    {-1000, -1000},
    {-1000, -1000},
    {-1000, -1000},
    {-1000, -1000},
    {-1000, -1000},
    {-1000, -1000}
};

#endif
