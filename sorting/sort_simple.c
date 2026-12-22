#include "push_swap.h"

static int	min_position(t_stack *stack)
{
	int	min;
	int	pos;
	int	i;

	min = stack->value;
	pos = 0;
	i = 0;
	while (stack)
	{
		if (stack->value < min)
		{
			min = stack->value;
			pos = i;
		}
		stack = stack->next;
		i++;
	}
	return (pos);
}

static void	bring_to_top(t_stack **a, int pos,t_bench *bench)
{
    int i = 0;
    while(i < pos)
    {
        ra(a,bench);
        i++;
    }
}

void sort_simple(t_stack **stack_a, t_stack **stack_b,
        t_bench *bench)
{
    int pos = 0;
    while(is_sorted(*stack_a) != 1)
    {
        pos = min_position(*stack_a);
        bring_to_top(stack_a, pos,bench);
        pb(stack_a ,stack_b,bench);
    }
    while(*stack_b)
    {
        pa(stack_a ,stack_b,bench);
    }
}