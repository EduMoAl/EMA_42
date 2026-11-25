/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 14:16:55 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/08 18:07:13 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

int	is_valid_number(char *str)
{
	long long	value;
	int			i;

	value = 0;
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		value = value * 10 + (str[i] - '0');
		if (value > 2147483648)
			return (0);
		i++;
	}
	if (str[0] != '-' && value > 2147483647)
		return (0);
	return (1);
}

int	all_valid(char **array)
{
	int	i;

	i = 0;
	while (array[i] != NULL)
	{
		if (!is_valid_number(array[i]))
			return (RETURN_ERROR);
		i++;
	}
	return (RETURN_OK);
}

int	choose_flag(char *str)
{
	if (ft_strncmp(str, "--simple", 10) == 0)
		return (QUADRATIC_METHOD);
	if (ft_strncmp(str, "--medium", 10) == 0)
		return (SQRT_METHOD);
	if (ft_strncmp(str, "--complex", 10) == 0)
		return (NLOGN_METHOD);
	if (ft_strncmp(str, "--adaptive", 11) == 0)
		return (ADAPTIVE_METHOD);
	return (NO_METHOD);
}

int	is_bench(char *str)
{
	if (ft_strncmp(str, "--bench", 8) == 0)
		return (BENCH_TRUE);
	return (BENCH_FALSE);
}
