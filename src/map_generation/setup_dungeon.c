/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** setup_dungeon.c
*/
#include "my.h"
#include "maps.h"
#include "statics.h"
#include "entity.h"

#include <stddef.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

static maps_t **setup_maps(void)
{
    maps_t **maps = malloc(sizeof(maps_t *) * NB_MAPS_LEVEL);
    int random = 0;

    logs(INFO, "Setting up maps...");
    if (maps == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    for (int i = 0; i < NB_MAPS_LEVEL; ++i) {
        maps[i] = malloc(sizeof(maps_t));
        random = (arc4random() % NB_MAPS + 1) - 1;
        maps[i]->id_filepath = random;
        maps[i]->id = i;
        maps[i]->map = get_map_from_file(random);
        if (maps[i]->map == NULL)
            return NULL;
        maps[i]->links = setup_empty_links();
    }
    logs(SUCCESS, "Setting up maps OK");
    return maps;
}

static void pars_info(pnj_t *pnj, char *buff)
{
    char **content = my_str_to_word_arr(buff, ';');
    int len = len_arr(content);

    free(buff);
    pnj->name = my_strdup(content[len - 1]);
    free(content[len - 1]);
    content[len - 1] = NULL;
    pnj->dialogue = content;
}

static void pars_pnj_file(pnj_t *pnj)
{
    char *buff;
    struct stat s;
    int fd = open(PNJS_FILE[pnj->id], O_RDONLY);

    if (fd == -1 || stat(PNJS_FILE[pnj->id], &s) == -1 || s.st_size == 0)
        return;
    buff = malloc(sizeof(char) * (s.st_size + 1));
    if (buff == NULL)
        return;
    if (read(fd, buff, s.st_size) == -1) {
        free(buff);
        return;
    }
    buff[s.st_size] = '\0';
    close(fd);
    pars_info(pnj, buff);
}

static sprite_t *set_sprite_txt(void)
{
    sfVector2f pos = {0, 765};
    sprite_t *display = malloc(sizeof(sprite_t));

    display->sprite = sfSprite_create();
    display->texture = sfTexture_createFromFile("assets/popup.png", NULL);
    sfSprite_setTexture(display->sprite, display->texture, sfTrue);
    sfSprite_setScale(display->sprite, (sfVector2f){0.98, 0.5});
    sfSprite_setPosition(display->sprite, pos);
    return display;
}

static text_t *set_text(void)
{
    text_t *text = malloc(sizeof(text_t));
    sfFont *font = sfFont_createFromFile(FONT);

    text->text = sfText_create();
    sfText_setPosition(text->text, (sfVector2f){100, 850});
    sfText_setFont(text->text, font);
    sfText_setColor(text->text, sfBlack);
    sfText_setCharacterSize(text->text, 40);
    text->sprite = set_sprite_txt();
    return text;
}

static void add_pnj(pnj_t *pnj, int i)
{
    pnj->id = i;
    pnj->id_room = -1;
    pnj->status_quest = NOT_DONE;
    pnj->dialogue_line = 0;
    pnj->is_talking = false;
    pnj->pos[0] = -1;
    pnj->pos[1] = -1;
    pnj->rect = (sfIntRect){0, 0, 32, 32};
    pnj->text = set_text();
    pnj->type = pnj->id + PNJ_INDEX;
    pars_pnj_file(pnj);
}

static pnj_t **setup_pnjs(void)
{
    pnj_t **pnjs = malloc(sizeof(pnj_t *) * NB_PNJ);

    for (size_t i = 0; i < NB_PNJ; i++) {
        pnjs[i] = malloc(sizeof(pnj_t));
        add_pnj(pnjs[i], i);
    }
    return pnjs;
}

dungeon_t *setup_dungeon(void)
{
    dungeon_t *dungeon = NULL;

    logs(INFO, "Setting up dungeon...");
    dungeon = malloc(sizeof(dungeon_t));
    if (dungeon == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    dungeon->floor = 0;
    dungeon->maps = setup_maps();
    if (dungeon->maps == NULL) {
        logs(ERROR, "Could not link maps to dungeon");
        return NULL;
    }
    if (setup_links_map(dungeon->maps) == 1)
        return NULL;
    dungeon->id_actuall_map = 0;
    dungeon->pnjs = setup_pnjs();
    logs(SUCCESS, "Setting up dungeon OK");
    return dungeon;
}
