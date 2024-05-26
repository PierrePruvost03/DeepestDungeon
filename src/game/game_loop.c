/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** game/gameloop.c
*/

#include "game.h"
#include "sprites.h"
#include "statics.h"
#include "my.h"

int game(display_t *display, entity_t *player)
{
    dungeon_t *dungeon = setup_dungeon(player);

    get_sprite_map(dungeon, player);
    if (!display->window || dungeon == NULL)
        return 84;
    sfMusic_play(display->sounds[BG_MUSIC_WAV]);
    sfMusic_setLoop(display->sounds[BG_MUSIC_WAV], sfTrue);
    while (sfRenderWindow_isOpen(display->window)) {
        event_listener(display, player, dungeon);
        main_display(dungeon, player, display);
    }
    sfMusic_stop(display->sounds[BG_MUSIC_WAV]);
    return save_game_in_file(dungeon, player);
}
