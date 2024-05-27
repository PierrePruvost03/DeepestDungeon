/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** load_save.c
*/

#include "game.h"
#include "my.h"
#include <fcntl.h>

int play_game_from_save(display_t *display, entity_t *player,
    dungeon_t *dungeon)
{
    int fake_to_remove = 0;
    get_sprite_map(dungeon, player);
    if (!display->window || dungeon == NULL)
        return 84;
    sfMusic_play(display->sounds[BG_MUSIC_WAV]);
    sfMusic_setLoop(display->sounds[BG_MUSIC_WAV], sfTrue);
    while (sfRenderWindow_isOpen(display->window)) {
        event_listener(display, player, dungeon, &fake_to_remove);
        main_display(dungeon, player, display);
    }
    sfMusic_stop(display->sounds[BG_MUSIC_WAV]);
    return 0;
}

static void setup_malloc_entity(entity_t *player)
{
    player->display[EXPLO_STATE] = malloc(sizeof(sprite_t));
    player->display[COMBAT_STATE] = malloc(sizeof(sprite_t));
    player->stats = malloc(sizeof(stats_t));
    player->mod = malloc(sizeof(stats_t));
    player->squad = malloc(sizeof(entity_t) * 4);
}

static void setup_malloc_dungeon(dungeon_t *dungeon)
{
    dungeon->display = malloc(sizeof(sprite_t));
    dungeon->pnjs = malloc(sizeof(pnj_t *) * 10);
}

sfBool set_save_from_file(display_t *display)
{
    dungeon_t *dungeon = NULL;
    entity_t *player = NULL;
    int fd = 0;

    return sfTrue;
    logs(INFO, "Loading game from file...");
    fd = open(SAVE_FILEPATH, O_RDONLY);
    if (fd != -1) {
        dungeon = malloc(sizeof(dungeon_t));
        player = malloc(sizeof(entity_t));
        setup_malloc_dungeon(dungeon);
        setup_malloc_entity(player);
        read(fd, dungeon, sizeof(dungeon_t));
        read(fd, player, sizeof(entity_t));
    } else {
        logs(ERROR, "Could not open the save file");
        return sfTrue;
    }
    logs(SUCCESS, "File loaded, launching game...");
    if (play_game_from_save(display, player, dungeon) == 84)
        return sfFalse;
    return sfTrue;
}
