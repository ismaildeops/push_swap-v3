NAME		= push_swap
CC			= cc
CFLAGS		= -Wall -Wextra -Werror

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRC			= main.c bench.c \
			  parsing/parse.c parsing/valid.c \
			  operations/operation_part_one.c operations/operation_part_two.c \
			  operations/operation_part_three.c \
			  utils/utlis.c utils/utlis_helpers.c \
			  sorting/adaptive.c sorting/disorder.c sorting/sort_simple.c \
			  sorting/sort_medium.c sorting/sort_medium_helpers.c \
			  sorting/sort_complex.c sorting/sort_small.c sorting/sort_small_helpers.c

OBJ			= $(SRC:.c=.o)

all: $(LIBFT) $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -I$(LIBFT_DIR) -c $< -o $@

clean:
	rm -f $(OBJ)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re
