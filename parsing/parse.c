#include "push_swap.h"

void	add_back(t_stack **stack, t_stack *new)
{
	t_stack	*curr;

	if (!stack || !new)
		return ;
	if (*stack == NULL)
	{
		*stack = new;
		return ;
	}
	curr = *stack;
	while (curr->next)
		curr = curr->next;
	curr->next = new;
}

int	add_arguments(t_stack **stack_a, char **args)
{
	t_stack	*new_node;
	int		i;

	if (!stack_a || !args)
		return (-1);
	i = 0;
	while (args[i])
	{
		if (!is_valid(args[i]))
			return (-1);
		new_node = malloc(sizeof(*new_node));
		if (!new_node)
			return (-1);
		new_node->index = 0;
		new_node->value = ft_atoi(args[i]);
		new_node->next = NULL;
		add_back(stack_a, new_node);
		i++;
	}
	return (1);
}

int	build_stack(t_stack **stack_a, int ac, char **av)
{
	char	**args;
	int		i;

	if (!stack_a || ac < 0 || (ac > 0 && !av))
		return (-1);
	*stack_a = NULL;
	i = 0;
	while (i < ac)
	{
		args = ft_split(av[i], ' ');
		if (!args)
			return (-1);
		if (!args[0] || add_arguments(stack_a, args) == -1)
		{
			free_split(args);
			return (-1);
		}
		free_split(args);
		i++;
	}
	return (1);
}
