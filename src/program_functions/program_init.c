/*
** EPITECH PROJECT, 2025
** init_program.c
** File description:
** main initialiser of the gamefiles
*/

#include "my.h"

/*
** Reset all fields of the object to default values.
** returns void.
*/
void clean_object(object_t *obj)
{
    if (!obj)
        return;
    memset(obj, 0, sizeof(object_t));
}

/*
** Reset specific fields of the base object.
** returns nothing.
*/
static void reset_object_fields(app_t *app)
{
    if (app->base->weapon) {
        app->base->weapon->ammo = 0;
        app->base->weapon->reload_time = 0.0f;
        app->base->weapon->is_aim = 0;
    }
}

/*
** Load and set up the loading screen background.
** returns void.
*/
void load_screen(app_t *app, char *location)
{
    if (!app || !location)
        return;
    if (!app->base)
        return;
    app->base->texture = sfTexture_createFromFile(location, NULL);
    if (!app->base->texture)
        return;
    app->base->sprite = sfSprite_create();
    if (!app->base->sprite) {
        sfTexture_destroy(app->base->texture);
        app->base->texture = NULL;
        return;
    }
    sfSprite_setTexture(app->base->sprite, app->base->texture, sfTrue);
    sfSprite_setPosition(app->base->sprite, (sfVector2f){0, 0});
    app->base->base = app;
    app->base->next = NULL;
    reset_object_fields(app);
    app->base->startscreen = 1;
}

/*
** Initialize the SFML window for the application.
** returns pointer to app_t on success, NULL on failure.
*/
static app_t *init_window(app_t *app, sfVideoMode const *vmode)
{
    if (!app)
        return NULL;
    app->window = sfRenderWindow_create(*vmode, "Hunter", sfClose, NULL);
    if (!app->window) {
        free(app);
        return NULL;
    }
    sfRenderWindow_setFramerateLimit(app->window, 60);
    sfRenderWindow_setMouseCursorVisible(app->window, sfFalse);
    return app;
}

/*
** Initialize the base object of the application.
** returns pointer to app_t on success, NULL on failure.
*/
static app_t *init_base_object(app_t *app)
{
    app->base = malloc(sizeof(object_t));
    if (!app->base) {
        sfRenderWindow_destroy(app->window);
        sfClock_destroy(app->clock);
        free(app);
        return NULL;
    }
    clean_object(app->base);
    return app;
}

/*
** Helper function to set up text object properties.
** returns void.
*/
static void set_text_init(object_t *text_obj)
{
    sfText_setString(text_obj->text, "Press ENTER to start!");
    sfText_setFont(text_obj->text, text_obj->font);
    sfText_setCharacterSize(text_obj->text, 50);
    sfText_setFillColor(text_obj->text, sfBlack);
    sfText_setPosition(text_obj->text, (sfVector2f){130, 500});
}

/*
** Sets up a printable text object.
** returns void.
*/
object_t *set_text(app_t *app)
{
    object_t *text_obj = malloc(sizeof(object_t));

    if (!text_obj)
        return NULL;
    clean_object(text_obj);
    text_obj->font = sfFont_createFromFile("assets/ui/letters.ttf");
    if (!text_obj->font) {
        free(text_obj);
        return NULL;
    }
    text_obj->text = sfText_create();
    if (!text_obj->text) {
        sfFont_destroy(text_obj->font);
        free(text_obj);
        return NULL;
    }
    return text_obj;
}

/*
** Helper function to make sure that the text is printed
** in the universal text function.
** returns nothing.
*/
static void set_text_helper(app_t *app)
{
    object_t *text_obj = set_text(app);

    set_text_init(text_obj);
    add_to_list(app, text_obj);
}

/*
** Helper function to initialize specific fields of the app.
** returns void.
*/
static void init_set_helper(app_t *app)
{
    app->dt = 0;
    app->els = NULL;
    app->spawn_timer = 0;
    app->spawn_interval = 2.0f + (rand() % 3);
    app->sound_buffer = NULL;
    app->sound = NULL;
    app->last_sound_location = NULL;
    app->music = NULL;
}

/*
** Initialize the entire application.
** returns pointer to app_t on success, NULL on failure.
*/
app_t *init_program(void)
{
    app_t *app = malloc(sizeof(app_t));
    sfVideoMode vmode = {800, 600, 32};

    srand(time(NULL));
    app = init_window(app, &vmode);
    if (!app)
        return NULL;
    app->clock = sfClock_create();
    if (!app->clock) {
        sfRenderWindow_destroy(app->window);
        free(app);
        return NULL;
    }
    if (!init_base_object(app))
        return NULL;
    init_set_helper(app);
    load_screen(app, "assets/bg/load_screen.png");
    set_text_helper(app);
    app->points = 0;
    return app;
}
