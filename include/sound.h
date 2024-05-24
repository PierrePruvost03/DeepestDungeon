/*
** EPITECH PROJECT, 2024
** B-MUL-200-PAR-2-1-myrpg-pierre.pruvost
** File description:
** sound.h
*/

#ifndef SOUND_H_
    #define SOUND_H_
    #include <SFML/Audio.h>

enum sounds {
    WRONG_WAV,
    HOVER_WAV,
    ATK_1_WAV,
    ATK_2_WAV,
    BUFF_WAV,
};

//Sounds paths
static const char *SOUND_PATH[] = {
    "assets/sound/wrong.wav",
    "assets/sound/hover.wav",
    "assets/sound/combat/attack_1.wav",
    "assets/sound/combat/attack_2.wav",
    "assets/sound/combat/buff.wav",
};

static const int NB_SOUNDS = sizeof(SOUND_PATH) / sizeof(char *);

////////// FUNCTIONS ///////////

sfMusic **init_sounds_array(void);
void free_sounds(sfMusic **arr);

#endif