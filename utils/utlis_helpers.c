#include "push_swap.h"

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

void free_split(char **args)
{
    int	i;

	i = 0;
	while (args[i])
	{
		free(args[i]);
		i++;
	}
	free(args);
}

void	sort_stack(t_stack **a, t_stack **b,
		char *flag, t_bench *stats)
{
	if (stack_size(*a) <= 5)
		sort_small(a, b, stack_size(*a), stats);
	else if (ft_strcmp(flag, "--simple") == 0)
		sort_simple(a, b, stats);
	else if (ft_strcmp(flag, "--medium") == 0)
		sort_medium(a, b, stats);
	else if (ft_strcmp(flag, "--complex") == 0)
		sort_complex(a, b, stats);
	else
		adaptive_sort(a, b, stats);
}

int	exit_error(t_stack **a)
{
	write(2, "Error\n", 6);
	free_stack(a);
	return (1);
}

void initial_bench(t_bench *bench)
{
    bench->sa = 0;
    bench->sb = 0;
    bench->ss = 0;
    bench->pa = 0;
    bench->pb = 0;
    bench->ra = 0;
    bench->rb = 0;
    bench->rr = 0;
    bench->rra = 0;
    bench->rrb = 0;
    bench->rrr = 0;
}