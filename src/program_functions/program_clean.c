/*
** EPITECH PROJECT, 2025
** program_clean.c
** File description:
** Deletes and free's objects
*/

#include "my.h"

/*
** Destroy and free an object and its resources.
** returns void.
*/
void object_destroy(object_t *obj)
{
    if (!obj)
        return;
    if (obj->sprite)
        sfSprite_destroy(obj->sprite);
    if (obj->texture)
        sfTexture_destroy(obj->texture);
    if (obj->text)
        sfText_destroy(obj->text);
    if (obj->font)
        sfFont_destroy(obj->font);
    free(obj);
}

/*
** Clean up the application and free all resources.
** returns void.
*/
void clean_up(app_t *app)
{
    object_t *current;
    object_t *next;

    if (!app)
        return;
    if (app->window)
        sfRenderWindow_destroy(app->window);
    if (app->clock)
        sfClock_destroy(app->clock);
    if (app->base)
        object_destroy(app->base);
    current = app->els;
    while (current) {
        next = current->next;
        object_destroy(current);
        current = next;
    }
    free(app);
}
