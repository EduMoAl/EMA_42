/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 15:24:13 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 08:37:35 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <limits.h> */

static int	log_10(long n)
{
	int	log;

	log = 0;
	while (n > 0)
	{
		n = n / 10;
		log++;
	}
	return (log);
}

static long	ft_abs(int n)
{
	if (n < 0)
		return ((-1) * (long)n);
	return (n);
}

static char	*case_zero(int n)
{
	char	*retval;

	if (n == 0)
	{
		retval = malloc(2 * sizeof(char));
		if (!retval)
			return (NULL);
		retval[0] = '0';
		retval[1] = '\0';
		return (retval);
	}
	return (NULL);
}

char	*ft_itoa(int n)
{
	int		size;
	long	n_abs;
	char	*v;

	if (n == 0)
		return (case_zero(n));
	n_abs = ft_abs(n);
	size = log_10(n_abs);
	if (n < 0)
		size++;
	v = malloc(sizeof(char) * (size + 1));
	if (!v)
		return (NULL);
	v[size] = '\0';
	while (size > 0)
	{
		v[size - 1] = (char)('0' + n_abs % 10);
		n_abs = n_abs / 10;
		size--;
	}
	if (n < 0)
		v[0] = '-';
	return (v);
}

/*
int	main(void)
{
	int		t[] = {0, 1, -1, 9, 10, -10, 42, -42, 1000000000, INT_MAX, INT_MIN};
	char	*r;
	int		i;

	i = 0;
	while (i < 11)
	{
		r = ft_itoa(t[i]);
		printf("%d -> \"%s\"\n", t[i], r);
		free(r);
		i++;
	}
	return (0);
}
*/
