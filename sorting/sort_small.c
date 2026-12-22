#include "push_swap.h"

void	sort_small(t_stack **a, t_stack **b, int size,t_bench *bench)
{
	if (size == 2)
		sort_two(a,bench);
	else if (size == 3)
		sort_three(a,bench);
	else if (size == 4)
		sort_four(a, b,bench);
	else if (size == 5)
		sort_five(a, b,bench);
}
