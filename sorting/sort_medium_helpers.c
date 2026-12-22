#include "push_swap.h"

int chunk_size(int total_size)
{
    int i;

    i = 0;
    while ((i + 1) * (i + 1) <= total_size)
        i++;
    return (i);
}

int get_target_count(int total_size, int current_chunk, int size)
{
    int remaining;

    remaining = total_size - (current_chunk * size);
    if (remaining > size)
        return (size);
    return (remaining);
}
