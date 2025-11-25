/*
** EPITECH PROJECT, 2025
** asset_target.c
** File description:
** Functions which are related to the target/aim
*/

#include "my.h"

/*
** Check if the duck has been hit based on positions and radius.
** returns 1 if hit, 0 otherwise.
*/
int check_hit(sfVector2f const *duck_pos,
    sfVector2i const *mouse_pos,
    float const *radius)
{
    float dx = duck_pos->x - mouse_pos->x;
    float dy = duck_pos->y - mouse_pos->y;
    float distance = dx * dx + dy * dy;

    return (distance <= (*radius) * (*radius));
}

/*
** Calculate the center position of the duck object.
** returns void.
*/
static void calculate_duck_center(app_t *app, object_t *current)
{
    app->bounds = sfSprite_getGlobalBounds(current->sprite);
    app->duck_pos.x = app->bounds.left + app->bounds.width / 2.0f;
    app->duck_pos.y = app->bounds.top + app->bounds.height / 2.0f;
}

/*
** Process the duck hit logic.
** returns 1 if hit, 0 otherwise.
*/
static int process_duck_hit(app_t *app,
    object_t *current,
    object_t *prev,
    float radius)
{
    calculate_duck_center(app, current);
    if (check_hit(&app->duck_pos, &app->mouse_pos, &radius)) {
        dead_duck(app, current);
        app->points += 10;
        return 1;
    }
    return 0;
}

/*
** Check if the current duck has been shot.
** returns 1 if hit, 0 otherwise.
*/
static int check_duck_shot(app_t *app,
    object_t *current,
    object_t *prev,
    float radius)
{
    if (!current->sprite || !current->is_animated)
        return 0;
    return process_duck_hit(app, current, prev, radius);
}

/*
** Handle shooting logic when the player clicks.
** returns void.
*/
void shooting_logic(app_t *app)
{
    object_t *current;
    object_t *prev;
    float hit_radius = 100.0f;

    if (!app || !app->els)
        return;
    app->mouse_pos = sfMouse_getPosition((const sfWindow *)app->window);
    current = app->els;
    prev = NULL;
    while (current) {
        if (check_duck_shot(app, current, prev, hit_radius))
            return;
        prev = current;
        current = current->next;
    }
    play_sound(app, "assets/ui/boo.mp3");
}

/*
** Validate and set up the target object.
** returns 1 on success, 0 on failure.
*/
static int check_valid(object_t *aim)
{
    if (!aim)
        return 0;
    if (!aim->weapon) {
        aim->weapon = malloc(sizeof(weapons_t));
        if (!aim->weapon)
            return 0;
        aim->weapon->ammo = 0;
        aim->weapon->reload_time = 0.0f;
        aim->weapon->is_aim = 1;
    } else {
        aim->weapon->is_aim = 1;
    }
    return 1;
}

/*
** Create and set up the target object.
** returns void.
*/
void make_target(app_t *app, char *location)
{
    object_t *aim = create_and_add(app, location);
    sfVector2u size;

    if (check_valid(aim)) {
        size = sfTexture_getSize(aim->texture);
        sfSprite_setOrigin(aim->sprite,
            (sfVector2f){size.x / 2.0f, size.y / 2.0f});
    }
}
