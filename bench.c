#include "push_swap.h"

static void	ft_putstr_fd(const char *str, int fd)
{
	int	i;

	i = 0;
	while (str[i])
	{
		write(fd, &str[i], 1);
		i++;
	}
}

static void	ft_putnbr_fd(long num, int fd)
{
	char	c;

	if (num < 0)
	{
		write(fd, "-", 1);
		num = -num;
	}
	if (num >= 10)
		ft_putnbr_fd(num / 10, fd);
	c = (num % 10) + '0';
	write(fd, &c, 1);
}

static void	ft_putdouble_fd(double num, int fd)
{
	long	scaled;
	long	integer;
	int		decimal;

	if (num < 0)
	{
		write(fd, "-", 1);
		num = -num;
	}
	scaled = (long)(num * 100 + 0.5);
	integer = scaled / 100;
	decimal = scaled % 100;
	ft_putnbr_fd(integer, fd);
	write(fd, ".", 1);
	if (decimal < 10)
		write(fd, "0", 1);
	ft_putnbr_fd(decimal, fd);
}

static int	total_operations(t_bench *stats)
{
	return (stats->sa + stats->sb + stats->ss
		+ stats->pa + stats->pb
		+ stats->ra + stats->rb + stats->rr
		+ stats->rra + stats->rrb + stats->rrr);
}

static void	print_count(const char *name, int count)
{
	ft_putstr_fd("[bench] ", 2);
	ft_putstr_fd(name, 2);
	ft_putstr_fd(": ", 2);
	ft_putnbr_fd(count, 2);
	ft_putstr_fd("\n", 2);
}

void	bench(double disorder, const char *algorithm,
		const char *complexity, t_bench *stats)
{
	ft_putstr_fd("[bench] Disorder: ", 2);
	ft_putdouble_fd(disorder * 100, 2);
	ft_putstr_fd("%\n[bench] Algorithm: ", 2);
	ft_putstr_fd(algorithm, 2);
	ft_putstr_fd(" (", 2);
	ft_putstr_fd(complexity, 2);
	ft_putstr_fd(")\n[bench] Total operations: ", 2);
	ft_putnbr_fd(total_operations(stats), 2);
	ft_putstr_fd("\n", 2);
	print_count("sa", stats->sa);
	print_count("sb", stats->sb);
	print_count("ss", stats->ss);
	print_count("pa", stats->pa);
	print_count("pb", stats->pb);
	print_count("ra", stats->ra);
	print_count("rb", stats->rb);
	print_count("rr", stats->rr);
	print_count("rra", stats->rra);
	print_count("rrb", stats->rrb);
	print_count("rrr", stats->rrr);
}
