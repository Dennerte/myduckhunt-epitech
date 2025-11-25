/*
** EPITECH PROJECT, 2025
** asset_ducks.c
** File description:
** Functions which are related to the ducks
*/

#include "my.h"

/*
** Set animation parameters for the duck object.
** returns void.
*/
static void object_set_animation(object_t *obj)
{
    if (!obj)
        return;
    obj->rect = (sfIntRect){0, 0, 128, 128};
    obj->anim_speed = 0.20f;
    obj->frame_width = 128;
    obj->max_offset = 128 * 3;
    obj->is_animated = sfTrue;
    obj->elapsed_time = 0;
    sfSprite_setTextureRect(obj->sprite, obj->rect);
}

/*
** Mark the duck as dead, change its texture,
** set its animation, and update its velocity to fall down.
** returns void.
*/
void dead_duck(app_t *app, object_t *duck)
{
    sfTexture *death_texture;

    if (!duck || !duck->sprite)
        return;
    play_sound(app, "assets/ui/shot.mp3");
    death_texture = sfTexture_createFromFile(
        "assets/duck/sprite_nd_d.png",
        NULL);
    if (!death_texture)
        return;
    if (duck->texture)
        sfTexture_destroy(duck->texture);
    duck->texture = death_texture;
    sfSprite_setTexture(duck->sprite, duck->texture, sfTrue);
    object_set_animation(duck);
    duck->velocity = (sfVector2f){0, 300};
}

/*
** Set the velocity of the duck object based on its type.
** Type 1: moves right-up, Type 2: moves left-up.
** returns void.
*/
static void object_set_velocity(object_t *obj, int type)
{
    if (!obj)
        return;
    if (type == 1)
        obj->velocity = (sfVector2f){rand() % 50 + 150, rand() % 150 + -200};
    if (type == 2)
        obj->velocity = (sfVector2f){rand() % -50 + -150, rand() % 150 + -200};
}

/*
** Update object position based on velocity and delta time
** returns void.
*/
static void object_update(object_t *obj, float dt)
{
    if (!obj)
        return;
    obj->position.x += obj->velocity.x * dt;
    obj->position.y += obj->velocity.y * dt;
    sfSprite_setPosition(obj->sprite, obj->position);
}

/*
** Load ducks into the application at random positions
** based on the type of duck (left).
** returns void.
*/
static void duck_type_left(app_t *app)
{
    object_t *duck;
    int x_pos;
    int y_pos;

    for (int i = 0; i < rand() % 4 + 1; i++) {
        duck = create_object("assets/duck/sprite_newduck_up_left.png");
        if (duck) {
            object_set_origin_center(duck);
            object_set_animation(duck);
            object_set_velocity(duck, 2);
            x_pos = rand() % 200 + 600;
            y_pos = 550;
            duck->position = (sfVector2f){x_pos, y_pos};
            sfSprite_setPosition(duck->sprite, duck->position);
            add_to_list_front(app, duck);
        }
    }
}

/*
** Load ducks into the application at random positions
** based on the type of duck (right).
** returns void.
*/
static void duck_type_right(app_t *app)
{
    object_t *duck;
    int x_pos;
    int y_pos;

    for (int i = 0; i < rand() % 4 + 1; i++) {
        duck = create_object("assets/duck/sprite_newduck_up_right.png");
        if (duck) {
            object_set_origin_center(duck);
            object_set_animation(duck);
            object_set_velocity(duck, 1);
            x_pos = rand() % 200;
            y_pos = 550;
            duck->position = (sfVector2f){x_pos, y_pos};
            sfSprite_setPosition(duck->sprite, duck->position);
            add_to_list_front(app, duck);
        }
    }
}

/*
** Load ducks into the application at random, either left or right type.
** returns void.
*/
void load_ducks(app_t *app)
{
    if (!app)
        return;
    if (rand() % 2 + 1 == 1) {
        duck_type_right(app);
    } else {
        duck_type_left(app);
    }
}
