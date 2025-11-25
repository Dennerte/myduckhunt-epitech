/*
** EPITECH PROJECT, 2025
** asset_sound.c
** File description:
** Functions which are related to sound
*/

#include "my.h"

/*
** Check and update the sound buffer if needed.
** returns 0 on success, 1 on failure.
*/
static int check_buffer(app_t *app, char *location)
{
    if (!app->sound_buffer || (app->last_sound_location &&
            my_strcmp(app->last_sound_location, location) != 0)) {
        if (app->sound_buffer)
            sfSoundBuffer_destroy(app->sound_buffer);
        app->sound_buffer = sfSoundBuffer_createFromFile(location);
        if (!app->sound_buffer)
            return 1;
        app->last_sound_location = location;
        if (app->sound)
            sfSound_setBuffer(app->sound, app->sound_buffer);
    }
    return 0;
}

/*
** Play a sound from the specified file location.
** Uses app structure to manage sound buffer and sound object.
** returns void.
*/
void play_sound(app_t *app, char *location)
{
    if (!app || !location)
        return;
    if (check_buffer(app, location))
        return;
    if (!app->sound) {
        app->sound = sfSound_create();
        if (!app->sound)
            return;
        sfSound_setBuffer(app->sound, app->sound_buffer);
    }
    sfSound_play(app->sound);
}
