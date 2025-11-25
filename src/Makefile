##
## EPITECH PROJECT, 2025
## Makefile
## File description:
## .
##

SRC =	main.c \
	program_functions/program_clean.c \
	program_functions/program_data.c \
	program_functions/program_events.c \
	program_functions/program_init.c \
	program_functions/program_objects.c \
	program_functions/program_run.c \
	program_functions/program_start_game.c \
	asset_functions/asset_background.c \
	asset_functions/asset_dog.c \
	asset_functions/asset_ducks.c \
	asset_functions/asset_environment.c \
	asset_functions/asset_points.c \
	asset_functions/asset_sound.c \
	asset_functions/asset_target.c

OBJ = $(SRC:.c=.o)

NAME = test

ARGS1 = -lcsfml-window -lcsfml-graphics -lcsfml-system -lcsfml-audio

all:	$(NAME)

$(NAME):
	clang -o $(NAME) $(SRC) $(ARGS1) -I../include/ -L../lib/my -lmy
	mv $(NAME) ../

debug:
	epiclang -o $(NAME) $(SRC) $(ARGS1) -I../include/ -L../lib/my -lmy -g3
	mv $(NAME) ../

fclean:
	find -name '*~' -delete -o -name '#*#' -delete
	cd ../ && rm -f $(NAME)

clean:
	find -name '*~' -delete -o -name '#*#' -delete

re: fclean all
