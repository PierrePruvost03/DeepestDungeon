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
    USE_BUTTON = 20,
    REM_BUTTON = 21,
    RED_BAR = 22,
    GREEN_BAR = 23,
    HP_BAR_1 = 24,
    CONFIRM_POPUP = 25,
    PROCEED = 26,
    CANCEL = 27,
    REMOVE_MEMBER = 28,
};

//Images paths
static const char *IMG_PATH[] = {
    "assets/test_background.jpg",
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
    "assets/inventory/use_button.png",
    "assets/inventory/remove_button.png",
    "assets/inventory/red_hp.png",
    "assets/inventory/green_hp.png",
    "assets/combat/HP_bar1.png",
    "assets/inventory/popup_confirmation.png",
    "assets/inventory/proceed.png",
    "assets/inventory/cancel.png",
    "assets/inventory/remove_member.png"
};

static const int SIZE_TAB = sizeof(IMG_PATH) / sizeof(char *);

//Image real size
//fill with real .png/.jpg image size {x, y}
static const sfVector2f IMG_SIZE[] = {
    {1920, 1080},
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
    {200, 80},
    {200, 80},
    {300, 12},
    {300, 12},
    {9, 64},
    {900, 507},
    {200, 80},
    {200, 80},
    {240, 80},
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
    {200, 80},
    {200, 80},
    {300, 12},
    {300, 12},
    {9, 64},
    {900, 507},
    {200, 80},
    {200, 80},
    {240, 80},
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
    {0, 0},
    {0, 0},
    {0, 0},
    {510, 280},
    {660, 650},
    {1000, 650},
    {400, 950}
};

#endif
