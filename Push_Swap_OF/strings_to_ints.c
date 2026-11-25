/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strings_to_ints.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 14:16:55 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/07 16:54:00 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	str_to_int(char *str)
{
	long long	value;
	int			i;

	value = 0;
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str[i] != '\0')
	{
		value = value * 10 + (str[i] - '0');
		i++;
	}
	if (str[0] == '-')
		value = -value;
	return ((int)value);
}

void	strings_to_ints(char **strings, int *a, int *b, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		a[i] = str_to_int(strings[i]);
		b[i] = 0;
		i++;
	}
}
