#include "push_swap.h"

void sa(t_stack **stack_a,t_bench *bench)
{
    if (swap_stack(stack_a))
    {
        write(1, "sa\n", 3);
        bench->sa++;
    }    
}

void sb(t_stack **stack_b,t_bench *bench)
{
    if (swap_stack(stack_b))
    {
        write(1, "sb\n", 3);
        bench->sb++;
    }    
}

void ss(t_stack **stack_a, t_stack **stack_b,t_bench *bench)
{
    int a;
    int b;

    a = swap_stack(stack_a);
    b = swap_stack(stack_b);
    if (a || b)
    {
        write(1, "ss\n", 3);
        bench->ss++;
    }    
}

void ra(t_stack **stack_a,t_bench *bench)
{
    if (rotate_stack(stack_a))
    {
        write(1, "ra\n", 3);
        bench->ra++;
    }    
}

void rra(t_stack **stack_a,t_bench *bench)
{
    if (reverse_rotate_stack(stack_a))
    {
        write(1, "rra\n", 4);
        bench->rra++;
    }    
}
