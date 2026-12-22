NAME    = push_swap
CC      = cc
CFLAGS  = 

SRC     = main.c bench.c initial_bench.c\
          parsing/parse.c parsing/valid.c \
          operations/operation_part_one.c operations/operation_part_two.c \
          operations/operation_part_three.c \
          libft/ft_atoi.c libft/ft_split.c \
          utils/utlis.c utils/utlis_helpers.c \
          sorting/adaptive.c sorting/disorder.c sorting/sort_simple.c \
          sorting/sort_medium.c sorting/sort_medium_helpers.c \
          sorting/sort_complex.c sorting/sort_small.c sorting/sort_small_helpers.c
OBJ     = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
