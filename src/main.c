/*
** EPITECH PROJECT, 2025
** CSFML main
** File description:
** .
*/

#include "my.h"

/*
** Display help information from README.txt to standard output.
** returns nothing.
*/
static void display_help(void)
{
    int fd;
    char buffer[1024];
    int bytes_read;

    fd = open("src/README.txt", O_RDONLY);
    if (fd == -1) {
        write(2, "Error: Could not open README.txt\n", 34);
        return;
    }
    bytes_read = read(fd, buffer, sizeof(buffer));
    while (bytes_read > 0) {
        write(1, buffer, bytes_read);
        bytes_read = read(fd, buffer, sizeof(buffer));
    }
    close(fd);
}

/*
** Check command-line arguments for help flag.
** returns 1 if help flag is present, 0 otherwise.
*/
static int check_arguments(int argc, char **argv)
{
    if (argc == 2 &&
        argv[1][0] == '-' &&
        argv[1][1] == 'h' &&
        argv[1][2] == '\0') {
        display_help();
        return 1;
    }
    return 0;
}

/*
** Main entry point of the application.
** returns 0 on success, 84 on failure.
*/
int main(int argc, char **argv)
{
    app_t *app;

    if (check_arguments(argc, argv))
        return 0;
    app = init_program();
    if (!app)
        return 84;
    main_loop(app);
    clean_up(app);
    return 0;
}
