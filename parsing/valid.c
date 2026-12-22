#include "push_swap.h"
#include <limits.h>

int	is_valid(char *str)
{
	unsigned long	value;
	unsigned long	limit;
	int				i;
	int				sign;
	int				digit;

	if (!str || !str[0])
		return (0);
	i = 0;
	sign = 1;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!str[i])
		return (0);
	limit = INT_MAX;
	if (sign < 0)
		limit = (unsigned long)INT_MAX + 1UL;
	value = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		digit = str[i] - '0';
		if (value > (limit - (unsigned long)digit) / 10)
			return (0);
		value = value * 10 + (unsigned long)digit;
		i++;
	}
	return (1);
}

int	duble_cates(t_stack *head)
{
	t_stack	*current;
	int		value;

	while (head)
	{
		value = head->value;
		current = head->next;
		while (current)
		{
			if (current->value == value)
				return (1);
			current = current->next;
		}
		head = head->next;
	}
	return (0);
}
