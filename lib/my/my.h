/*
** EPITECH PROJECT, 2025
** Main header - Game template
** File description:
** Central include for all game components
*/

#ifndef MY_H
    #define MY_H

    #include <unistd.h>
    #include <stdio.h>
    #include <stdlib.h>
    #include <fcntl.h>
    #include <time.h>
    #include <string.h>
    #include <SFML/Graphics.h>
    #include <SFML/Audio.h>
    #include <SFML/System.h>

/*
** Forward declaration for app_t (needed because object_t references it)
*/
typedef struct app_s app_t;

/*
** Background and Environment structs
*/
typedef struct {
    int ref_num;
    char *location;
} background_t;

/*
** Array of predefined backgrounds
*/
extern const background_t backgrounds[];

/*
** Array of predefined environments
*/
typedef struct {
    int ref_num;
    char *location;
} environment_t;

/*
** Array of predefined environments
*/
extern const environment_t environments[];

/*
** Weapons struct
*/
typedef struct {
    int ammo;
    float reload_time;
    int is_aim;
} weapons_t;

/*
** Object struct with linked-list pointer
*/
typedef struct object_s {
    app_t *base;
    sfTexture *texture;
    sfSprite *sprite;
    sfText *text;
    sfFont *font;
    weapons_t *weapon;
    sfVector2f position;
    sfVector2f velocity;
    sfBool is_animated;
    sfIntRect rect;
    float anim_speed;
    int frame_width;
    int max_offset;
    float elapsed_time;
    int startscreen;
    struct object_s *next;
} object_t;

/*
** Application struct (holds window, clock, dt and object list head)
*/
typedef struct app_s {
    object_t *base;
    object_t *els;
    sfRenderWindow *window;
    sfClock *clock;
    float dt;
    float spawn_timer;
    float spawn_interval;
    sfVector2i mouse_pos;
    sfVector2f duck_pos;
    sfFloatRect bounds;
    sfSoundBuffer *sound_buffer;
    sfSound *sound;
    char *last_sound_location;
    sfMusic *music;
    int points;
} app_t;


// Object functions (program_objects.c)
void object_clear(object_t *obj);
void object_destroy(object_t *obj);
void clean_object(object_t *obj);
object_t *create_object(const char *location);
void add_to_list(app_t *app, object_t *obj);
void add_to_list_front(app_t *app, object_t *obj);
object_t *create_and_add(app_t *app, const char *location);
void object_set_origin_center(object_t *obj);

// Initialization functions (program_init.c)
app_t *init_program(void);
void load_screen(app_t *app, char *location);

// Cleanup functions (program_clean.c)
void clean_up(app_t *app);

// Event handling functions (program_events.c)
void handle_events(app_t *app);

// Game loop functions (program_run.c)
void main_loop(app_t *app);
void draw(app_t *app);

// Game start functions (program_start_game.c)
void start_game(app_t *app);

// Background functions (asset_background.c)
void change_background(app_t *app, int ref_num);
void load_environment(app_t *app);

// Duck functions (asset_ducks.c)
void load_ducks(app_t *app);
void dead_duck(app_t *app, object_t *duck);

// Target/shooting functions (asset_target.c)
void make_target(app_t *app, char *location);
void shooting_logic(app_t *app);
int check_hit(sfVector2f const *duck_pos,
    sfVector2i const *mouse_pos,
    float const *radius);

// Dog functions (asset_dog.c)
void load_dog(app_t *app);
void play_sound(app_t *app, char *sound_location);

// Text/UI functions
object_t *set_text(app_t *app);
void set_points_helper(app_t *app);
void move_points_to_front(app_t *app);

// Utility functions (my_strcmp.c)
int my_strcmp(char *s1, char *s2);

#endif
