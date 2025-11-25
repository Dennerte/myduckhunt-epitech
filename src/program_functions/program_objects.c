/*
** EPITECH PROJECT, 2025
** program.c
** File description:
** All the functions that help creating objects
** and adding them to the linked list.
*/

#include "my.h"

/*
** Set the origin of the object to its center.
** returns void.
*/
void object_set_origin_center(object_t *obj)
{
    sfVector2u size;

    if (!obj || !obj->texture)
        return;
    size = sfTexture_getSize(obj->texture);
    sfSprite_setOrigin(obj->sprite,
        (sfVector2f){size.x / 2.0f, size.y / 2.0f});
}

/*
** Add an object to the end of the application's linked list.
** returns void.
*/
void add_to_list(app_t *app, object_t *obj)
{
    object_t *current;

    if (!app || !obj)
        return;
    obj->next = NULL;
    obj->base = app;
    if (!app->els) {
        app->els = obj;
        return;
    }
    current = app->els;
    while (current->next)
        current = current->next;
    current->next = obj;
}

/*
** Add an object to the front of the application's linked list.
** returns void.
*/
void add_to_list_front(app_t *app, object_t *obj)
{
    if (!app || !obj)
        return;
    obj->base = app;
    obj->next = app->els;
    app->els = obj;
}

/*
** Create an object from the specified file location.
** returns pointer to object_t on success, NULL on failure.
*/
object_t *create_object(const char *location)
{
    object_t *obj = malloc(sizeof(object_t));

    if (!obj)
        return NULL;
    clean_object(obj);
    obj->texture = sfTexture_createFromFile(location, NULL);
    if (!obj->texture) {
        free(obj);
        return NULL;
    }
    obj->sprite = sfSprite_create();
    if (!obj->sprite) {
        sfTexture_destroy(obj->texture);
        free(obj);
        return NULL;
    }
    sfSprite_setTexture(obj->sprite, obj->texture, sfTrue);
    return obj;
}

/*
** Helper function to create an object and add it to the app's list.
** returns pointer to object_t on success, NULL on failure.
*/
object_t *create_and_add(app_t *app, const char *location)
{
    object_t *obj = create_object(location);

    if (!obj)
        return NULL;
    add_to_list(app, obj);
    return obj;
}
