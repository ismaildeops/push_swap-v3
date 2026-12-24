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

static const char	*bench_algorithm(char *flag, int size,
		double disorder_value)
{
	if (size <= 5)
		return ("Small");
	if (ft_strcmp(flag, "--simple") == 0)
		return ("Simple");
	if (ft_strcmp(flag, "--medium") == 0)
		return ("Medium");
	if (ft_strcmp(flag, "--complex") == 0)
		return ("Complex");
	if (disorder_value < 0.2)
		return ("Simple");
	if (disorder_value < 0.5)
		return ("Medium");
	return ("Complex");
}

static const char	*bench_complexity(char *flag, int size,
		double disorder_value)
{
	if (size <= 5 || ft_strcmp(flag, "--simple") == 0)
		return ("O(n^2)");
	if (ft_strcmp(flag, "--medium") == 0)
		return ("O(n^2)");
	if (ft_strcmp(flag, "--complex") == 0)
		return ("O(n log n)");
	if (disorder_value < 0.5)
		return ("O(n^2)");
	return ("O(n log n)");
}

static int	parse_flags(int ac, char **av, char **flag, int *bench_mode)
{
	int	first_arg;

	first_arg = 1;
	while (first_arg < ac && is_flag(av[first_arg]))
	{
		if (ft_strcmp(av[first_arg], "--bench") == 0)
			*bench_mode = 1;
		else
			*flag = av[first_arg];
		first_arg++;
	}
	return (first_arg);
}

static void	print_benchmark(char *flag, int size, double disorder_value,
		t_bench *stats)
{
	bench(disorder_value,
		bench_algorithm(flag, size, disorder_value),
		bench_complexity(flag, size, disorder_value), stats);
}

static int	load_input(t_stack **a, int ac, char **av, char *flag)
{
	if (build_stack(a, ac, av) == -1 || duble_cates(*a) == 1)
		return (-1);
	if (ft_strcmp(flag, "--small") == 0 && stack_size(*a) > 5)
		return (-1);
	assign_index(*a);
	return (0);
}

static int	run_project(int ac, char **av, int first_arg, char *flag,
		int bench_mode)
{
	t_stack	*a;
	t_stack	*b;
	t_bench	stats;
	int		size;
	double	disorder_value;

	a = NULL;
	b = NULL;
	if (load_input(&a, ac - first_arg, av + first_arg, flag) == -1)
		return (exit_error(&a));
	size = stack_size(a);
	initial_bench(&stats);
	disorder_value = disorder(a);
	if (!is_sorted(a))
		sort_stack(&a, &b, flag, &stats);
	if (bench_mode)
		print_benchmark(flag, size, disorder_value, &stats);
	free_stack(&a);
	free_stack(&b);
	return (0);
}

int	main(int ac, char **av)
{
	char	*flag;
	int		first_arg;
	int		bench_mode;

	if (ac < 2)
		return (0);
	flag = "--adaptive";
	bench_mode = 0;
	first_arg = parse_flags(ac, av, &flag, &bench_mode);
	if (first_arg >= ac)
		return (0);
	return (run_project(ac, av, first_arg, flag, bench_mode));
}
