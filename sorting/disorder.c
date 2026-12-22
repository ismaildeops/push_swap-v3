#include "push_swap.h"

double	disorder(t_stack *stack_a)
{
	t_stack		*next;
	long long	mistakes;
	long long	total_pairs;

	mistakes = 0;
	total_pairs = 0;
	while (stack_a)
	{
		next = stack_a->next;
		while (next)
		{
			total_pairs++;
			if (stack_a->value > next->value)
				mistakes++;
			next = next->next;
		}
		stack_a = stack_a->next;
	}
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)total_pairs);
}
