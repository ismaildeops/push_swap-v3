NAME = libft.a
src = ft_atoi.c ft_split.c
obj = $(src:.c=.o)
CFLAGS		= -Wall -Wextra -Werror
CC			= cc

all: $(NAME)

$(NAME):$(obj)
	ar rcs $(NAME) $(obj)
%.o:%.c 
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(obj)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re	