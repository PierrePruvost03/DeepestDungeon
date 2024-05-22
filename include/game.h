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

#ifndef GAME_H_
    #define GAME_H_
////////// STRUCTURE //////////

typedef struct display_s {
    sfRenderWindow *window;
    sprite_t *tab;
    sfVector2f resolution;
} display_t;

//game
int game(display_t *display, entity_t *entity);
void find_p_in_map(maps_t *map, pnj_t *pnj);
void manage_pnj(dungeon_t *d, entity_t *p, display_t *display);
int game_launcher(void);

//sprites
sprite_t *init_spritesarray(void);
void destroy_sprites(sprite_t *sprites);
display_t *setup_display(sfRenderWindow *window);

//display
sfImage *draw_wall(int x, int y, char **map);
sfImage *draw_ground(sfTexture *texture, int map_x, int map_y);
void draw_bg_square(dungeon_t *dungeon, int bg_asset, int x, int y);
void draw_square(dungeon_t *dungeon, char **map, int x, int y);
void get_sprite_map(dungeon_t *dungeon, entity_t *player);
void change_map(dungeon_t *dungeon, entity_t *player);
void main_display(dungeon_t *dungeon, entity_t *player, display_t *display);

//events
void event_listener(display_t *display, entity_t *entity, dungeon_t *dungeon);

//menus
void parameters(display_t *display);
void inventory(display_t *display, entity_t *player);
void display_inventory(display_t *display, entity_t *player, sfText *text,
    int *selection);

//utils
sfText *init_text(sfFont *font, sfVector2f pos, sfColor color, int size);
int is_in_hitbox(sfVector2i pos, int index);

#endif
