#include "push_swap.h"

static int	is_flag(char *arg)
{
	return (ft_strcmp(arg, "--simple") == 0
		|| ft_strcmp(arg, "--medium") == 0
		|| ft_strcmp(arg, "--complex") == 0
		|| ft_strcmp(arg, "--adaptive") == 0
		|| ft_strcmp(arg, "--small") == 0
		|| ft_strcmp(arg, "--bench") == 0);
}

static char	*bench_complexity(char *flag, int size)
{
	if (size <= 5 || ft_strcmp(flag, "--simple") == 0)
		return ("O(n^2)");
	if (ft_strcmp(flag, "--medium") == 0)
		return ("O(n^2)");
	if (ft_strcmp(flag, "--complex") == 0)
		return ("O(n log n)");
	return ("O(n^2)");
}
static int	parse_flags(int ac, char **av, char **flag, int *bench)
{
	int	i;

	i = 1;
	while (i < ac && is_flag(av[i]))
	{
		if (ft_strcmp(av[i], "--bench") == 0)
			*bench = 1;
		else
			*flag = av[i];
		i++;
	}
	return (i);
}

static int	validate_input(t_stack **a, int ac, char **av, char *flag)
{
	if (build_stack(a, ac, av) == -1 || duble_cates(*a))
		return (-1);
	if (ft_strcmp(flag, "--small") == 0 && stack_size(*a) > 5)
		return (-1);
	return (0);
}

int	main(int ac, char **av)
{
	t_stack	*a;
	t_stack	*b;
	t_bench	stats;
	char	*flag;
	int		bench;
	int		i;

	if (ac < 2)
		return (0);
	a = NULL;
	b = NULL;
	flag = "--adaptive";
	bench = 0;
	i = parse_flags(ac, av, &flag, &bench);
	if (i == ac)
		return (0);
	if (validate_input(&a, ac - i, av + i, flag) == -1)
		return (exit_error(&a));
	assign_index(a);
	initial_bench(&stats);
	sort_stack(&a, &b, flag, &stats);
	free_stack(&a);
	free_stack(&b);
	return (0);
}