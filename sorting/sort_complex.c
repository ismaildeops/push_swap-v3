#include "push_swap.h"

int get_max_bits(t_stack *a)
{
    int pos;
    int i;
    int max_num;
    int bits;

    pos = position_of_max_rank(a);
    i = 0;
    while (i < pos)
    {
        a = a->next;
        i++;
    }
    max_num = a->index;
    bits = 0;
    while (max_num)
    {
        bits++;
        max_num = max_num >> 1;
    }
    return (bits);
}

void    sort_complex(t_stack **stack_a, t_stack **stack_b,t_bench *bench)
{
    int i;
    int j;
    int size;
    int max_bits;

    i = 0;
    size = stack_size(*stack_a);
    max_bits = get_max_bits(*stack_a);
    while (i < max_bits)
    {
        j = 0;
        while (j < size)
        {
            if (((*stack_a)->index >> i & 1) == 0)
                pb(stack_a, stack_b,bench);
            else
                ra(stack_a,bench);
            j++;
        }
        while (*stack_b)
            pa(stack_a, stack_b,bench);
        i++;
    }
}
