/*
** EPITECH PROJECT, 2024
** init_pnjs
** File description:
** init pnjs from file
*/

#include <fcntl.h>
#include <sys/stat.h>

#include "entity.h"
#include "statics.h"
#include "my.h"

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

void add_pnj(pnj_t *pnj, int i)
{
    pnj->id = i;
    pnj->co_room = (sfVector2i){0, 0};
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

pnj_t **setup_pnjs(void)
{
    pnj_t **pnjs = malloc(sizeof(pnj_t *) * NB_PNJ);

    for (size_t i = 0; i < NB_PNJ; i++) {
        pnjs[i] = malloc(sizeof(pnj_t));
        add_pnj(pnjs[i], i);
    }
    return pnjs;
}