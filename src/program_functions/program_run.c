/*
** EPITECH PROJECT, 2025
** run_program.c
** File description:
** All the functions for the main loop
*/

#include "my.h"

/*
** Draw all objects and the background to the window.
** returns void.
*/
void draw(app_t *app)
{
    object_t *current;

    if (!app)
        return;
    sfRenderWindow_clear(app->window, sfBlack);
    if (app->base->sprite)
        sfRenderWindow_drawSprite(app->window, app->base->sprite, NULL);
    current = app->els;
    while (current) {
        if (current->sprite)
            sfRenderWindow_drawSprite(app->window, current->sprite, NULL);
        if (current->text)
            sfRenderWindow_drawText(app->window, current->text, NULL);
        current = current->next;
    }
    sfRenderWindow_display(app->window);
}

/*
** Helper function to update animations for a single object.
** returns void.
*/
static void update_animations_helper(app_t *app, object_t *current)
{
    if (current->elapsed_time >= current->anim_speed) {
        current->rect.left += current->frame_width;
        if (current->rect.left >= current->max_offset)
            current->rect.left = 0;
        sfSprite_setTextureRect(current->sprite, current->rect);
        current->elapsed_time = 0;
    }
}

/*
** Update animations for all animated objects.
** returns nothing.
*/
void update_animations(app_t *app)
{
    object_t *current = app->els;

    while (current) {
        if (current->is_animated) {
            current->elapsed_time += app->dt;
            update_animations_helper(app, current);
        }
        current = current->next;
    }
}

/*
** Update positions of all objects based on their velocities.
** returns nothing.
*/
void update_positions(app_t *app)
{
    object_t *current = app->els;

    while (current) {
        if (current->velocity.x != 0 || current->velocity.y != 0) {
            current->position.x += current->velocity.x * app->dt;
            current->position.y += current->velocity.y * app->dt;
            sfSprite_setPosition(current->sprite, current->position);
        }
        current = current->next;
    }
}

/*
** Update duck spawning based on spawn timer and interval.
** returns void.
*/
void update_duck_spawning(app_t *app)
{
    if (!app)
        return;
    app->spawn_timer += app->dt;
    if (app->spawn_timer >= app->spawn_interval) {
        load_ducks(app);
        app->spawn_timer = 0;
        app->spawn_interval = 2.0f + (rand() % 3);
    }
}

/*
** Main loop of the application.
** returns nothing.
*/
void main_loop(app_t *app)
{
    if (!app->music) {
        app->music = sfMusic_createFromFile("assets/bg/bg_music.mp3");
        if (app->music) {
            sfMusic_setLoop(app->music, sfTrue);
            sfMusic_play(app->music);
        }
    }
    while (sfRenderWindow_isOpen(app->window)) {
        app->dt = sfTime_asSeconds(sfClock_restart(app->clock));
        handle_events(app);
        if (!app->base->startscreen) {
            update_animations(app);
            update_positions(app);
            set_points_helper(app);
            update_duck_spawning(app);
        }
        draw(app);
    }
}
