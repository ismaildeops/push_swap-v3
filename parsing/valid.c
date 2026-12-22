#include "push_swap.h"

int is_valid(char *str)
{
    if(str[0] == '\0')
        return 0;    
    int i = 0;
    if(str[i] == '-' || str[i] == '+')
        i++;
    while (str[i])
    {
        if (str[i] >= '0' && str[i] <= '9')
            i++;
        else
            return 0;
    }
    return 1;
}

int duble_cates(t_stack *head)
{
    while (head)
    {
        int value = head->value;
        t_stack *current = head->next;
        while (current)
        {
            if(current->value == value)
                return 1;
            current = current->next;
        }
        head = head->next;
    }
    return 0;
}
