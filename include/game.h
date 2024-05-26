/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game.h
*/
#include "sprites.h"
#include "statics.h"
#include "entity.h"
#include "maps.h"
#include "sound.h"

#ifndef GAME_H_
    #define GAME_H_

//Window default background color
static const sfColor BG_DEFAULT_COLOR = {24, 19, 38, 255};

////////// STRUCTURE //////////

typedef struct display_s {
    sfRenderWindow *window;
    sprite_t *tab;
    sfMusic **sounds;
    sfVector2f resolution;
} display_t;

//game
int lobby_loop(display_t *display);
int game(display_t *display, entity_t *entity);
void set_pnj_in_map(maps_t *map, pnj_t **pnj);
void manage_pnj(dungeon_t *d, entity_t *p, display_t *display, int *run_game);
display_t *setup_display(sfRenderWindow *window);
int game_launcher(void);

//display
int draw_square(dungeon_t *dungeon, int index, int x, int y);
sprite_t get_ground(int map_x, int map_y);
void display_map(sprite_t *map, display_t *display);
void get_sprite_map(dungeon_t *dungeon, entity_t *player);
void change_map(dungeon_t *dungeon, entity_t *player);
void main_display(dungeon_t *dungeon, entity_t *player, display_t *display);

//events
void move_key(entity_t *player, display_t *display, dungeon_t *dungeon);
void event_listener(display_t *display, entity_t *entity, dungeon_t *dungeon,
    int *run_game);
void manage_heal(dungeon_t *dungeon, entity_t *player, display_t *display);
void manage_chest(dungeon_t *dungeon, entity_t *player, display_t *display);
void get_an_item(entity_t *player, int chance);

//menus
void parameters(display_t *display, int *run_game);
void inventory(display_t *display, entity_t *player);
void display_inventory(display_t *display, entity_t *player, sfText *text,
    int *selection);
int chose_stat(display_t *display, entity_t *player, entity_t *upgrading);
int hero_selection(display_t *display, sprite_t *sprites);
int is_in_hitbox_menu(sfVector2i pos, int index);
sfIntRect get_rect_menu(int index, int offset);
void help_popup(display_t *display, sprite_t *sprites);

//utils
sfText *init_text(sfFont *font, sfVector2f pos, sfColor color, int size);
int is_in_hitbox(sfVector2i pos, int index);
void level_up_entity(entity_t *entity, display_t *display,
    int identity, int lvl_gain);
void play_sound(sfMusic *sound);

////////////// SAVES //////////////

    #define SAVE_FILEPATH "src/saves/deepest_dungeon.save"

sfBool set_save_from_file(display_t *display);
int save_game_in_file(dungeon_t *dungeon, entity_t *player);

#endif
