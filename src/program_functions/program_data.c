/*
** EPITECH PROJECT, 2025
** program_data.c
** File description:
** Global data definitions
*/

#include "my.h"

/*
** Background definitions with reference numbers and file locations.
*/
const background_t backgrounds[] = {
    {'1', "assets/bg/load_screen.png"},
    {'2', "assets/bg/main_menu.png"},
    {'3', "assets/bg/game_bg.png"},
    {'4', "assets/bg/pause.png"},
    {'\0', NULL}
};

/*
** Environment definitions with reference numbers and file locations.
*/
const environment_t environments[] = {
    {'1', "assets/environment/ground.png"},
    {'2', "assets/environment/clouds1.png"},
    {'3', "assets/environment/clouds2.png"},
    {'\0', NULL}
};
