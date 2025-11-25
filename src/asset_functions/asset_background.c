/*
** EPITECH PROJECT, 2025
** program.c
** File description:
** Functions for changing the background
** and adding them to the linked list.
*/

#include "my.h"


/*
** Helper function to change background in a loop.
** returns void.
*/
static void change_background_loop(app_t *app, int ref_num, int i)
{
    sfTexture *new_texture;
    char bref = backgrounds[i].ref_num;

    if ((bref >= '0' && bref <= '9' && (bref - '0') == ref_num) ||
        bref == (char)ref_num) {
        new_texture = sfTexture_createFromFile(backgrounds[i].location, NULL);
        if (!new_texture)
            return;
        if (app->base->texture)
            sfTexture_destroy(app->base->texture);
        app->base->texture = new_texture;
        if (app->base->sprite)
            sfSprite_setTexture(app->base->sprite, app->base->texture, sfTrue);
        return;
    }
}

/*
** Change the background of the application
** based on the provided reference number.
** returns void.
*/
void change_background(app_t *app, int ref_num)
{
    if (!app || !ref_num)
        return;
    for (int i = 0; backgrounds[i].ref_num != '\0'; i++) {
        change_background_loop(app, ref_num, i);
    }
    app->base->startscreen = 0;
}
