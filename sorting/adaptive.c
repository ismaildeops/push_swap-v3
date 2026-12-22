#include "push_swap.h"

void    adaptive_sort(t_stack **stack_a, t_stack **stack_b,t_bench *bench)
{
    double d;

    d = disorder(*stack_a);

    if (d < 0.2)
        sort_simple(stack_a, stack_b,bench);
    else if (d < 0.5)
        sort_medium(stack_a, stack_b,bench);
    else
        sort_complex(stack_a, stack_b,bench);
}
