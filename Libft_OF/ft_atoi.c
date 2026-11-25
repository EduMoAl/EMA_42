/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 10:19:57 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/03 10:37:51 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <stdlib.h> */

int	ft_atoi(const char *str)
{
	int				i;
	int				sign;
	unsigned long	retval;

	i = 0;
	retval = 0;
	sign = 1;
	while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
		retval = retval * 10 + (str[i++] - '0');
	return ((int)(retval * sign));
}

/*
int	main(void)
{
	char	*t[] = {"42", "-42", "+42", "   42", "\t\n 42abc", "--42", "+-42",
		"abc", "", "0", "-0", "2147483647", "-2147483648", "000123", "4 2"};
	int		i;

	i = 0;
	while (i < 15)
	{
		printf("\"%s\": ft=%d libc=%d %s\n", t[i], ft_atoi(t[i]), atoi(t[i]),
			ft_atoi(t[i]) == atoi(t[i]) ? "OK" : "KO");
		i++;
	}
	return (0);
}
*/
