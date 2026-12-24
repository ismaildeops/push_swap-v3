
#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
#include <limits.h>

typedef struct s_bench
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_bench;

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;

/* Benchmark */
void	initial_bench(t_bench *bench);
void	bench(double disorder, const char *algorithm,
		const char *complexity, t_bench *bench);
double	disorder(t_stack *stack);
int	exit_error(t_stack **a);
void	sort_stack(t_stack **a, t_stack **b,
		char *flag, t_bench *stats);
char	*bench_algorithm(char *flag, int size);
/* Stack */
int		is_sorted(t_stack *stack_a);
int		stack_size(t_stack *stack);
int		build_stack(t_stack **stack, int ac, char **av);
void	assign_index(t_stack *stack_a);
void	add_back(t_stack **stack, t_stack *new);
void	free_stack(t_stack **stack);

/* Validation */
int		is_valid(char *str);
int		duble_cates(t_stack *head);
int		ft_atoi(const char *nptr);
int		ft_strcmp(char *s1, char *s2);

/* Basic stack operations */
int		swap_stack(t_stack **stack);
int		rotate_stack(t_stack **stack);
int		reverse_rotate_stack(t_stack **stack);

/* Push_swap operations */
void	sa(t_stack **stack_a,t_bench *bench);
void	sb(t_stack **stack_b,t_bench *bench);
void	ss(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	pa(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	pb(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	ra(t_stack **stack_a,t_bench *bench);
void	rb(t_stack **stack_b,t_bench *bench);
void	rr(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	rra(t_stack **stack_a,t_bench *bench);
void rrb(t_stack **stack_b, t_bench *bench);
void rrr(t_stack **stack_a, t_stack **stack_b, t_bench *bench);

/* Sorting algorithms */
void	sort_simple(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	sort_medium(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	sort_complex(t_stack **a, t_stack **b,t_bench *bench);
void	adaptive_sort(t_stack **stack_a, t_stack **stack_b,t_bench *bench);
void	sort_small(t_stack **a, t_stack **b, int size,t_bench *bench);
void	sort_three(t_stack **a,t_bench *bench);
void	sort_two(t_stack **a,t_bench *bench);
void	sort_four(t_stack **a, t_stack **b,t_bench *bench);
void	sort_five(t_stack **a, t_stack **b,t_bench *bench);

/* Sorting helpers */
int		position_of_max_rank(t_stack *stack_a);
int		chunk_size(int total_size);
int		get_target_count(int total_size, int current_chunk, int size);

/* Split */
char	**ft_split(char const *s, char c);
void	free_split(char **args);

#endif
