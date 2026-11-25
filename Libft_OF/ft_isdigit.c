/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:21:31 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:21:58 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

int	ft_isdigit(int c)
{
	if (c > 47 && c < 58)
		return (1);
	return (0);
}

/*
int	main(void)
{
	int	c;
	int	errors;

	errors = 0;
	c = -1;
	while (c < 256)
	{
		if (!!ft_isdigit(c) != !!isdigit(c))
		{
			printf("KO: c = %d\n", c);
			errors++;
		}
		c++;
	}
	printf("ft_isdigit: %s\n", errors ? "KO" : "OK");
	return (0);
}
*/
