/*
** EPITECH PROJECT, 2025
** start_game.c
** File description:
** .
*/

#include "my.h"

/*
** Start the game by setting up the background,
** environment, dog, points, and target.
** returns nothing.
*/
void start_game(app_t *app)
{
    if (!app)
        return;
    change_background(app, 3);
    load_environment(app);
    load_dog(app);
    move_points_to_front(app);
    make_target(app, "assets/ui/sprite_aim.png");
    app->spawn_timer = 0;
    app->spawn_interval = 2.0f + (rand() % 3);
}
