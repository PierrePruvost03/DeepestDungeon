/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** combat.h
*/
#include "game.h"

#ifndef COMBAT_H_
    #define COMBAT_H_

//////////////// STATICS ////////////////

    #define COMBAT_BG "assets/combat_bg.jpg"
    #define NB_ENTITY_SQUAD 4

// Animation clock
    #define CLOCK_RESTART 5.0
    #define ANIMATION_SPEED 0.2

// Played status
    #define PLAYED 1
    #define WAIT 0

// Capacity spots
    #define CAPA_SQUARE_SIZE 80
    #define CAPA_SQUARE_POS_X 300
    #define CAPA_SQUARE_POS_Y 865
    #define CAPA_SQUARE_SPLIT 20

//////////////// STRUCTURE ////////////////

typedef struct combat_s {
    entity_t **field;
    int index_clock;
    sfClock *clock;
    int turn;
    int *played;
} combat_t;

//////////////// FUNCTION ////////////////

/* Main loop */
void combat_loop(sfRenderWindow *window, entity_t *player);
sfBool is_combat_start(dungeon_t *dungeon, entity_t *player);

/* Events */
void combat_event_manager(sfRenderWindow *window, combat_t *info);

/* Set up */
combat_t *set_combat(entity_t *player, entity_t *monster);
sprite_t *set_background(combat_t *info);

/* Display */
void draw_combat(sfRenderWindow *window, combat_t *info, sprite_t *background);

/* Animation */
void anim_idle_field(combat_t *info);

/* Status */
sfBool is_alive(entity_t *entity);
void change_sprite_action(entity_t *entity, int action);

//////////////// ANIMATION ////////////////
void anim_idle_field(combat_t *info);

    #define NB_ANIMATION_ENTITY 9

//Combat animation
enum combat_anim {
    IDLE,
    DEAD,
    HURT,
    CAPA_1,
    CAPA_2,
    CAPA_3,
    CAPA_4,
    WALK,
    RUN,
};

typedef struct animation_s {
    char *path;
    int nb_anim;
    int x_max;
    int y_max;
    int frame_x;
} animation_t;


static animation_t COMBAT_ANIMATION[7][NB_ANIMATION_ENTITY] = {
    {
        {"assets/characters/combat_sprites/knight/Idle.png",
            4, 290, 86, 72},
        {"assets/characters/combat_sprites/knight/Dead.png",
            6, 480, 86, 72},
        {"assets/characters/combat_sprites/knight/Hurt.png",
            6, 480, 86, 72},
    },
    {
        {"assets/characters/combat_sprites/wizard_wanderer/Idle.png",
            8, 1024, 128, 128},
        {"assets/characters/combat_sprites/wizard_wanderer/Dead.png",
            4, 512, 128, 128},
        {"assets/characters/combat_sprites/wizard_wanderer/Hurt.png",
            4, 512, 128, 128},
        {"assets/characters/combat_sprites/wizard_wanderer/Attack_1.png",
            7, 896, 128, 128},
        {"assets/characters/combat_sprites/wizard_wanderer/Attack_2.png",
            9, 1152, 128, 128},
        {"assets/characters/combat_sprites/wizard_wanderer/Magic_arrow.png",
            6, 768, 128, 128},
        {"assets/characters/combat_sprites/wizard_wanderer/Magic_sphere.png",
            16, 2048, 128, 128},
    },
    {NULL},
    {NULL},
    {
        {"assets/characters/combat_sprites/skeleton_warrior/Idle.png",
            7, 896, 128, 128},
        {"assets/characters/combat_sprites/skeleton_warrior/Dead.png",
            4, 512, 128, 128},
        {"assets/characters/combat_sprites/skeleton_warrior/Hurt.png",
            2, 256, 128, 128},
        {"assets/characters/combat_sprites/skeleton_warrior/Attack_1.png",
            5, 640, 128, 128},
        {"assets/characters/combat_sprites/skeleton_warrior/Attack_2.png",
            6, 768, 128, 128},
    },
    {
        {"assets/characters/combat_sprites/skeleton_spearman/Idle.png",
            7, 896, 128, 128},
        {"assets/characters/combat_sprites/skeleton_spearman/Dead.png",
            5, 640, 128, 128},
        {"assets/characters/combat_sprites/skeleton_spearman/Hurt.png",
            3, 384, 128, 128},
        {"assets/characters/combat_sprites/skeleton_spearman/Attack_1.png",
            4, 512, 128, 128},
    },
    {
        {"assets/characters/combat_sprites/skeleton_archer/Idle.png",
            7, 896, 128, 128},
        {"assets/characters/combat_sprites/skeleton_archer/Dead.png",
            5, 640, 128, 128},
        {"assets/characters/combat_sprites/skeleton_archer/Hurt.png",
            2, 256, 128, 128},
        {"assets/characters/combat_sprites/skeleton_archer/Attack_1.png",
            5, 640, 128, 128},
    },
};

#endif
