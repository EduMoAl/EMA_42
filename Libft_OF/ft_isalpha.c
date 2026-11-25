/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isalpha.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 15:24:43 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 19:18:39 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

int	ft_isalpha(int c)
{
	if ((c > 64 && c < 91) || (c > 96 && c < 123))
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
		if (!!ft_isalpha(c) != !!isalpha(c))
		{
			printf("KO: c = %d\n", c);
			errors++;
		}
		c++;
	}
	printf("ft_isalpha: %s\n", errors ? "KO" : "OK");
	return (0);
}
*/
