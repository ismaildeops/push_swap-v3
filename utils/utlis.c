#include "push_swap.h"

void assign_index(t_stack *stack_a)
{
    t_stack *first;
    t_stack *second;
    first = stack_a;
    int count;
    while (first)
    {
        count = 0;
        second = stack_a;
        while (second)
        {
            if (second->value < first->value)
                count++;
            first->index = count;
            second = second->next;
        }
        first = first->next;
    }
}

char	*bench_algorithm(char *flag, int size)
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

int is_sorted(t_stack *stack_a)
{
    t_stack *next;
    while(stack_a)
    {
        next = stack_a->next;
        while(next)
        {
            if(stack_a->value < next->value)
                next = next->next;
            else
                return 0;
        }
        stack_a = stack_a->next;
    }

    return 1;
}

int stack_size(t_stack *stack)
{
	int size = 0;
	while(stack)
	{
		stack = stack->next;
		size++;
	}
	return size;
}

void free_stack(t_stack **stack)
{
    t_stack *save;
    while (*stack)
    {   
        save = (*stack)->next;
        free(*stack);
        *stack = save;
    }
}
