/*
** EPITECH PROJECT, 2025
** program_events.c
** File description:
** Handles all the events that take place during the game
*/

#include "my.h"

/*
** Helper function to check startscreen.
** returns nothing.
*/
static void check_startscreen(app_t *app)
{
    if (app->base->startscreen) {
        app->base->startscreen = 0;
        start_game(app);
    }
}

/*
** Check and update the target position based on mouse movement.
** returns nothing.
*/
static void check_target_position(app_t *app, sfEvent event)
{
    object_t *current = app->els;

    while (current) {
        if (current->weapon && current->weapon->is_aim && current->sprite) {
            sfSprite_setPosition(current->sprite,
                (sfVector2f){event.mouseMove.x, event.mouseMove.y});
            break;
        }
        current = current->next;
    }
}

/*
** Handle all events in the application window.
** returns nothing.
*/
void handle_events(app_t *app)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(app->window, &event)) {
        if (event.type == sfEvtClosed)
            sfRenderWindow_close(app->window);
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape)
            sfRenderWindow_close(app->window);
        if (event.type == sfEvtMouseMoved)
            check_target_position(app, event);
        if (event.type == sfEvtKeyPressed &&
            (event.key.code == sfKeyEnter || event.key.code == sfKeyReturn)) {
            check_startscreen(app);
        }
        if (event.type == sfEvtMouseButtonPressed &&
            event.mouseButton.button == sfMouseLeft) {
            shooting_logic(app);
        }
    }
}
