/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ilaakoub <ilaakoub@student.1337.ma>        +#+  +#+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/12 18:22:00 by ilaakoub          #+#    #+#             */
/*   Updated: 2026/11/09 09:57:02 by ilaakoub         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	is_space(char c)
{
	return (c == ' ' || (c >= 9 && c <= 13));
}

int	ft_atoi(const char *nptr)
{
	unsigned long	n;
	unsigned long	limit;
	int				digit;
	int				sign;

	if (!nptr)
		return (0);
	n = 0;
	sign = 1;
	while (is_space(*nptr))
		nptr++;
	if (*nptr == '+' || *nptr == '-')
	{
		if (*nptr == '-')
			sign = -1;
		nptr++;
	}
	limit = INT_MAX;
	if (sign < 0)
		limit = (unsigned long)INT_MAX + 1UL;
	while (*nptr >= '0' && *nptr <= '9')
	{
		digit = *nptr - '0';
		if (n > (limit - (unsigned long)digit) / 10)
			return (0);
		n = n * 10 + (unsigned long)digit;
		nptr++;
	}
	if (sign < 0)
	{
		if (n == (unsigned long)INT_MAX + 1UL)
			return (INT_MIN);
		return (-(int)n);
	}
	return ((int)n);
}
