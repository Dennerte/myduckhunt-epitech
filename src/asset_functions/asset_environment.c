/*
** EPITECH PROJECT, 2025
** asset_environment.c
** File description:
** Functions which are related to the environment
*/

#include "my.h"

/*
** Load environment assets into the application.
** returns void.
*/
void load_environment(app_t *app)
{
    if (!app)
        return;
    for (int i = 0; environments[i].ref_num != '\0'; i++) {
        create_and_add(app, environments[i].location);
    }
}
