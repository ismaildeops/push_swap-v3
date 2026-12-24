NAME	= push_swap
CC		= cc
CFLAGS	?= -Wall -Wextra -Werror

SRC		= main.c bench.c initial_bench.c \
		  parsing/parse.c parsing/valid.c \
		  operations/operation_part_one.c operations/operation_part_two.c \
		  operations/operation_part_three.c \
		  libft/ft_atoi.c libft/ft_split.c \
		  utils/utlis.c utils/utlis_helpers.c \
		  sorting/adaptive.c sorting/disorder.c sorting/sort_simple.c \
		  sorting/sort_medium.c sorting/sort_medium_helpers.c \
		  sorting/sort_complex.c sorting/sort_small.c sorting/sort_small_helpers.c
OBJ		= $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c push_swap.h
	$(CC) $(CFLAGS) -I. -c $< -o $@

test: $(NAME)
	@set -eu; \
	if [ ! -x ./checker_linux ]; then \
		echo "checker_linux is required for make test"; exit 1; \
	fi; \
	tmp=$$(mktemp -d); trap 'rm -rf "$$tmp"' EXIT; \
	for input in "2 1" "1 3 2" "3 2 1 4 5"; do \
		result=$$(./$(NAME) $$input | ./checker_linux $$input); \
		if [ "$$result" != "OK" ]; then \
			echo "FAIL: $$input ($$result)"; exit 1; \
		fi; \
	done; \
	result=$$(./$(NAME) --complex 4 67 3 87 23 | ./checker_linux 4 67 3 87 23); \
	if [ "$$result" != "OK" ]; then \
		echo "FAIL: strategy flag / first argument ($$result)"; exit 1; \
	fi; \
	result=$$(./$(NAME) --small 5 2 1 3 | ./checker_linux 5 2 1 3); \
	if [ "$$result" != "OK" ]; then \
		echo "FAIL: --small accepted-size test ($$result)"; exit 1; \
	fi; \
	if ./$(NAME) --small 6 5 4 3 2 1 >"$$tmp/out" 2>"$$tmp/err"; then \
		echo "FAIL: --small accepted more than five values"; exit 1; \
	fi; \
	if [ "$$(cat "$$tmp/err")" != "Error" ] || [ -s "$$tmp/out" ]; then \
		echo "FAIL: --small invalid-size error output"; exit 1; \
	fi; \
	result=$$(./$(NAME) 2147483647 -2147483648 | ./checker_linux 2147483647 -2147483648); \
	if [ "$$result" != "OK" ]; then \
		echo "FAIL: valid integer boundaries ($$result)"; exit 1; \
	fi; \
	for input in "" "+" "-" "abc" "1a" "  " "2147483648" "-2147483649" "1 1"; do \
		if ./$(NAME) "$$input" >"$$tmp/out" 2>"$$tmp/err"; then \
			echo "FAIL: invalid input accepted: [$$input]"; exit 1; \
		fi; \
		if [ "$$(cat "$$tmp/err")" != "Error" ] || [ -s "$$tmp/out" ]; then \
			echo "FAIL: invalid-input error output: [$$input]"; exit 1; \
		fi; \
	done; \
	./$(NAME) --bench --complex 7 1 6 2 5 3 4 >"$$tmp/ops" 2>"$$tmp/bench"; \
	result=$$(./checker_linux 7 1 6 2 5 3 4 <"$$tmp/ops"); \
	if [ "$$result" != "OK" ] || ! grep -q "Algorithm: Complex" "$$tmp/bench"; then \
		echo "FAIL: benchmark stream or strategy label"; exit 1; \
	fi; \
	operations=$$(wc -l <"$$tmp/ops" | tr -d ' '); \
	total=$$(awk -F ': ' '/Total operations:/ {print $$2}' "$$tmp/bench"); \
	if [ "$$operations" != "$$total" ]; then \
		echo "FAIL: benchmark operation count"; exit 1; \
	fi; \
	echo "All push_swap tests passed."

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all test clean fclean re
