#include "push_swap.h"

int position_of_max_rank(t_stack *stack)
{
    int max;
    int pos;
    int max_pos;

    max = stack->index;
    pos = 0;
    max_pos = 0;
    while (stack)
    {
        if (stack->index > max)
        {
            max = stack->index;
            max_pos = pos;
        }
        stack = stack->next;
        pos++;
    }
    return (max_pos);
}

static void push_chunks(t_stack **stack_a, t_stack **stack_b,t_bench *bench)
{
    int total_size;
    int size_of_chunk;
    int current_chunk;
    int pushed;
    int target;

    total_size = stack_size(*stack_a);
    if (total_size == 0)
        return ;
    size_of_chunk = chunk_size(total_size);
    current_chunk = 0;
    pushed = 0;
    target = get_target_count(total_size, current_chunk, size_of_chunk);
    while (*stack_a)
    {
        if ((*stack_a)->index / size_of_chunk == current_chunk)
        {
            pb(stack_a, stack_b,bench);
            pushed++;
            if (pushed == target)
            {
                current_chunk++;
                pushed = 0;
                target = get_target_count(total_size, current_chunk, size_of_chunk);
            }
        }
        else
            ra(stack_a,bench);
    }
}

static void push_max_in_b(t_stack **stack_a, t_stack **stack_b,t_bench *bench)
{
    while (*stack_b)
    {
        int pos = position_of_max_rank(*stack_b);
        int size = stack_size(*stack_b);
        int i = 0;

        if (pos <= size / 2)
        {
            while (i < pos)
            {
                rb(stack_b,bench);
                i++;
            }
        }
        else
        {
            while (i < size - pos)
            {
                rrb(stack_b,bench);
                i++;
            }
        }
        pa(stack_a, stack_b,bench);
    }
}


void sort_medium(t_stack **stack_a, t_stack **stack_b,t_bench *bench)
{
    push_chunks(stack_a, stack_b,bench);
    push_max_in_b(stack_a, stack_b,bench);
}
