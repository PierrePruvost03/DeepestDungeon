/*
** EPITECH PROJECT, 2024
** rpg
** File description:
** my.h
*/

#ifndef MY_H_
    #define MY_H_

    #define ERROR 1
    #define INFO 0

void free_arr(char **arr);
char **my_str_to_word_arr(char const *str, char c);
void logs(int status, char *line);
void setup_logs_file(void);
int check_env(char **env);
int len_arr(char **arr);

#endif
