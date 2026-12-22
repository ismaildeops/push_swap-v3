#include "push_swap.h"

void sort_two(t_stack **a,t_bench *bench)
{
	sa(a,bench);
}

void	sort_three(t_stack **a,t_bench *bench)
{
	if ((*a)->value < (*a)->next->value
		&& (*a)->value < (*a)->next->next->value
		&& (*a)->next->value > (*a)->next->next->value)
	{
		sa(a,bench);
		ra(a,bench);
	}
	else if ((*a)->value > (*a)->next->value
		&& (*a)->value > (*a)->next->next->value
		&& (*a)->next->value > (*a)->next->next->value)
	{
		sa(a,bench);
		rra(a,bench);
	}
	else if ((*a)->value < (*a)->next->value
		&& (*a)->value > (*a)->next->next->value
		&& (*a)->next->value > (*a)->next->next->value)
		rra(a,bench);
	else if ((*a)->value > (*a)->next->value
		&& (*a)->value < (*a)->next->next->value
		&& (*a)->next->value < (*a)->next->next->value)
		sa(a,bench);
	else if ((*a)->value > (*a)->next->value
		&& (*a)->value > (*a)->next->next->value
		&& (*a)->next->value < (*a)->next->next->value)
		ra(a,bench);
}

void	push_min(t_stack **a, t_stack **b, int size,t_bench *bench)
{
	int		min;
	int		pos;
	int		i;
	t_stack	*tmp;

	min = (*a)->value;
	pos = 0;
	i = 0;
	tmp = *a;
	while (tmp)
	{
		if (tmp->value < min)
		{
			min = tmp->value;
			pos = i;
		}
		tmp = tmp->next;
		i++;
	}
	if (pos <= size / 2)
		while (pos-- > 0)
			ra(a,bench);
	else
		while (pos++ < size)
			rra(a,bench);
	pb(a, b,bench);
}

void sort_four(t_stack **a, t_stack **b,t_bench *bench)
{
	push_min(a,b,4,bench);
	sort_three(a,bench);
	pa(a,b,bench);
}

void sort_five(t_stack **a, t_stack **b,t_bench *bench)
{
	push_min(a,b,5,bench);
	push_min(a,b,4,bench);
	sort_three(a,bench);
	pa(a,b,bench);
	pa(a,b,bench);
}
