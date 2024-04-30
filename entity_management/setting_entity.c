/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** setting_entity.c
*/
#include "entity.h"
#include "combat.h"
#include "my.h"
#include "maps.h"
#include <stdio.h>
#include <string.h>

static int get_nb_lines(char const *filepath)
{
    FILE *stream = fopen(filepath, "r");
    int nb_lines = 0;
    char *line = NULL;
    size_t size;

    if (stream == NULL) {
        logs(ERROR, "Could not open map file");
        return -1;
    }
    while (getline(&line, &size, stream) != -1)
        if (line[0] != '\n')
            nb_lines += 1;
    if (nb_lines < 6)
        logs(ERROR, "Missing info entity file");
    fclose(stream);
    return nb_lines;
}

static char *dup_line(char *line)
{
    char *new_line = malloc(sizeof(char) * strlen(line));

    if (new_line == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    for (int i = 0; line[i] != '\0' && line[i] != '\n'; ++i)
        new_line[i] = line[i];
    new_line[strlen(line) - 1] = '\0';
    return new_line;
}

static char **get_file_as_arr(FILE *stream, int nb_lines)
{
    char **file = NULL;
    char *line = NULL;
    size_t size;

    file = malloc(sizeof(char *) * (nb_lines + 1));
    if (file == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    for (int i = 0; getline(&line, &size, stream) != -1; ++i)
        file[i] = dup_line(line);
    free(line);
    file[nb_lines] = NULL;
    return file;
}

static stats_t *set_stats(char *line)
{
    char **line_arr = my_str_to_word_arr(line, ';');
    stats_t *stats = NULL;

    if (len_arr(line_arr) != 6) {
        logs(ERROR, "Wrong line entity stats");
        free_arr(line_arr);
        return NULL;
    }
    stats = malloc(sizeof(stats_t));
    stats->ATK = atoi(line_arr[0]);
    stats->HP = atoi(line_arr[1]);
    stats->SPD = atoi(line_arr[2]);
    stats->CRT = atoi(line_arr[3]);
    stats->PRE = atoi(line_arr[4]);
    stats->PRO = atoi(line_arr[5]);
    free_arr(line_arr);
    return stats;
}

static stats_t *set_mod_empty(void)
{
    stats_t *stats = malloc(sizeof(stats_t));

    stats->ATK = 0;
    stats->HP = 0;
    stats->SPD = 0;
    stats->CRT = 0;
    stats->PRE = 0;
    stats->PRO = 0;
    return stats;
}

static equipment_t *set_equipment_empty(void)
{
    equipment_t *equipment = malloc(sizeof(equipment_t));

    equipment->ring = NULL;
    equipment->trinket = NULL;
    return equipment;
}

static void set_entity_sprite(entity_t *entity, int entity_enum, int state)
{
    entity->display[state] = malloc(sizeof(sprite_t));
    entity->display[state]->sprite = sfSprite_create();
    if (state == EXPLO_STATE) {
        entity->display[state]->texture = sfTexture_createFromFile(
            ENTITY_EXPLO_SPRITE_FILEPATH[entity_enum], NULL
        );
        entity->rect = (sfIntRect){45, 55, 220, 220};
        sfSprite_setTexture(entity->display[state]->sprite,
            entity->display[state]->texture, sfTrue);
        sfSprite_setPosition(entity->display[state]->sprite, (sfVector2f){
            MAP_VISIBLE_X / 2, MAP_VISIBLE_Y / 2
        });
        sfSprite_setTextureRect(entity->display[state]->sprite, entity->rect);
        sfSprite_setScale(entity->display[state]->sprite, (sfVector2f){0.38, 0.38});
    }
    if (state == COMBAT_STATE) {
        entity->display[state]->texture = sfTexture_createFromFile(
            COMBAT_ANIMATION[entity_enum]->path, NULL
        );
        entity->rect = (sfIntRect){0, 0, 128, 128};
        sfSprite_setTexture(entity->display[state]->sprite,
            entity->display[state]->texture, sfTrue);
        sfSprite_setTextureRect(entity->display[state]->sprite, entity->rect);
        sfSprite_setScale(entity->display[state]->sprite, (sfVector2f){3, 3});
    }
}

static entity_t **set_entity_squad(entity_t *actuall_entity)
{
    entity_t **squad = malloc(sizeof(entity_t *) * NB_ENTITY_SQUAD);

    for (int i = 0; i < NB_ENTITY_SQUAD - 1; ++i)
        squad[i] = NULL;
    squad[NB_ENTITY_SQUAD - 1] = actuall_entity;
    return squad;
}

static entity_t *set_entity(char **file, int entity_enum)
{
    entity_t *entity = malloc(sizeof(entity_t));

    entity->id = entity_enum;
    if (entity == NULL) {
        logs(ERROR, "Malloc failed");
        return NULL;
    }
    for (int i = 0; file[i] != NULL; ++i) {
        if (strcmp(file[i], NAME_ENT) == 0 && file[i + 1] != NULL)
            entity->name = strdup(file[i + 1]);
        if (strcmp(file[i], STATS_ENT) == 0 && file[i + 1] != NULL)
            entity->stats = set_stats(file[i + 1]);
        if (strcmp(file[i], CAPA_ENT) == 0 && file[i + 1] != NULL)
            i += 1;
    }
    entity->mod = set_mod_empty();
    entity->equipment = set_equipment_empty();
    set_entity_sprite(entity, entity_enum, EXPLO_STATE);
    set_entity_sprite(entity, entity_enum, COMBAT_STATE);
    entity->pos = malloc(sizeof(int) * 2);
    entity->squad = set_entity_squad(entity);
    return entity;
}

entity_t *setting_entity_from_file(int entity_enum)
{
    FILE *stream = NULL;
    entity_t *entity = NULL;
    char **file_arr = NULL;
    int nb_lines = get_nb_lines(ENTITY_INFO_FILEPATH[entity_enum]);

    logs(INFO, "Setting entity from file...");
    stream = fopen(ENTITY_INFO_FILEPATH[entity_enum], "r");
    if (stream == NULL || nb_lines < 6) {
        logs(ERROR, "Wrong file reading");
        return NULL;
    }
    file_arr = get_file_as_arr(stream, nb_lines);
    fclose(stream);
    if (file_arr == NULL)
        return NULL;
    entity = set_entity(file_arr, entity_enum);
    if (entity == NULL)
        return NULL;
    logs(SUCCESS, "Entity set OK");
    return entity;
}
