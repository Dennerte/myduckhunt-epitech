/*
** EPITECH PROJECT, 2025
** asset_dog.c
** File description:
** Functions which are related to the dog
*/

#include "my.h"

/*
** Load and position the dog object in the application.
** returns void.
*/
void load_dog(app_t *app)
{
    object_t *dog;
    int x_pos;
    int y_pos;

    if (!app)
        return;
    dog = create_and_add(app, "assets/dog/Sitting_dog.png");
    if (dog) {
        object_set_origin_center(dog);
        x_pos = 50;
        y_pos = 450;
        dog->position = (sfVector2f){x_pos, y_pos};
        sfSprite_setPosition(dog->sprite, dog->position);
    }
}
