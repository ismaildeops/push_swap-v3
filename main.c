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

static void	sort_stack(t_stack **a, t_stack **b,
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

static int	exit_error(t_stack **a)
{
	write(2, "Error\n", 6);
	free_stack(a);
	return (1);
}

static const char	*bench_algorithm(char *flag, int size)
{
	if (size <= 5)
		return ("Small");
	if (ft_strcmp(flag, "--simple") == 0)
		return ("Simple");
	if (ft_strcmp(flag, "--medium") == 0)
		return ("Medium");
	if (ft_strcmp(flag, "--complex") == 0)
		return ("Complex");
	return ("Adaptive");
}

static const char	*bench_complexity(char *flag, int size)
{
	if (size <= 5 || ft_strcmp(flag, "--simple") == 0)
		return ("O(n^2)");
	if (ft_strcmp(flag, "--medium") == 0)
		return ("O(n^2)");
	if (ft_strcmp(flag, "--complex") == 0)
		return ("O(n log n)");
	return ("O(n^2)");
}

int	main(int ac, char **av)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_bench		stats;
	int			first_arg;
	int			bench_mode;
	int			size;
	double		initial_disorder;
	char		*flag;

	if (ac < 2)
		return (0);
	stack_a = NULL;
	stack_b = NULL;
	bench_mode = 0;
	flag = "--adaptive";
	first_arg = 1;
	while (first_arg < ac && is_flag(av[first_arg]))
	{
		if (ft_strcmp(av[first_arg], "--bench") == 0)
			bench_mode = 1;
		else
			flag = av[first_arg];
		first_arg++;
	}
	if (first_arg >= ac)
		return (0);
	if (build_stack(&stack_a, ac - first_arg, av + first_arg) == -1)
		return (exit_error(&stack_a));
	if (duble_cates(stack_a) == 1)
		return (exit_error(&stack_a));
	size = stack_size(stack_a);
	if (ft_strcmp(flag, "--small") == 0 && size > 5)
		return (exit_error(&stack_a));
	assign_index(stack_a);
	initial_bench(&stats);
	initial_disorder = disorder(stack_a);
	if (!is_sorted(stack_a))
		sort_stack(&stack_a, &stack_b, flag, &stats);
	if (bench_mode)
		bench(initial_disorder, bench_algorithm(flag, size),
			bench_complexity(flag, size), &stats);
	free_stack(&stack_a);
	free_stack(&stack_b);
	return (0);
}
