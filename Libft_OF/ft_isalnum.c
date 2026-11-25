/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalnum.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:28:48 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:29:45 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

int	ft_isalnum(int c)
{
	if ((c > 64 && c < 91) || (c > 96 && c < 123) || (c > 47 && c < 58))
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
		if (!!ft_isalnum(c) != !!isalnum(c))
		{
			printf("KO: c = %d\n", c);
			errors++;
		}
		c++;
	}
	printf("ft_isalnum: %s\n", errors ? "KO" : "OK");
	return (0);
}
*/
