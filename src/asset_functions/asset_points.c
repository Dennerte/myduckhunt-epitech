/*
** EPITECH PROJECT, 2025
** asset_points.c
** File description:
** Functions to print the points on the screen
*/

#include "my.h"

/*
** Find the points text object in the list.
** returns pointer to text object or NULL.
*/
static object_t *find_points_text(app_t *app)
{
    object_t *current = app->els;

    while (current) {
        if (current->text && current->font)
            return current;
        current = current->next;
    }
    return NULL;
}

/*
** Helper function to remove text object from the list.
** returns pointer to removed text object.
*/
static object_t *remove_text_helper(object_t *current,
    object_t *prev,
    object_t **prev_out,
    app_t *app)
{
    if (prev)
        prev->next = current->next;
    else
        app->els = current->next;
    *prev_out = prev;
    return current;
}

/*
** Remove text object from the list and return it.
** returns pointer to text object or NULL.
*/
static object_t *remove_text_from_list(app_t *app, object_t **prev_out)
{
    object_t *current = app->els;
    object_t *prev = NULL;

    while (current) {
        if (current->text && current->font) {
            return remove_text_helper(current, prev, prev_out, app);
        }
        prev = current;
        current = current->next;
    }
    return NULL;
}

/*
** Append text object to the end of the list.
** returns nothing.
*/
static void append_to_end(app_t *app, object_t *text_obj)
{
    object_t *current = app->els;

    if (!current) {
        app->els = text_obj;
        text_obj->next = NULL;
        return;
    }
    while (current->next)
        current = current->next;
    current->next = text_obj;
    text_obj->next = NULL;
}

/*
** Move the points text object to the end of the list
** so it renders on top of other objects.
** returns nothing.
*/
void move_points_to_front(app_t *app)
{
    object_t *text_obj = NULL;
    object_t *prev = NULL;

    if (!app || !app->els)
        return;
    text_obj = remove_text_from_list(app, &prev);
    if (!text_obj)
        return;
    append_to_end(app, text_obj);
}

/*
** Convert integer to string manually.
** returns void.
*/
static void int_to_str(int num, char *str)
{
    int i = 0;
    int temp = num;
    int len = 0;

    if (num == 0) {
        str[0] = '0';
        str[1] = '\0';
        return;
    }
    while (temp > 0) {
        temp /= 10;
        len++;
    }
    str[len] = '\0';
    i = len - 1;
    while (num > 0) {
        str[i] = (num % 10) + '0';
        num /= 10;
        i--;
    }
}

/*
** Helper function to make sure that the text is printed
** in the universal text function.
** returns nothing.
*/
void set_points_helper(app_t *app)
{
    object_t *text_obj;
    char points_str[50];

    if (!app)
        return;
    text_obj = find_points_text(app);
    if (!text_obj)
        return;
    int_to_str(app->points, points_str);
    sfText_setString(text_obj->text, points_str);
    sfText_setCharacterSize(text_obj->text, 40);
    sfText_setFillColor(text_obj->text, sfBlack);
    sfText_setPosition(text_obj->text, (sfVector2f){30, 530});
}
