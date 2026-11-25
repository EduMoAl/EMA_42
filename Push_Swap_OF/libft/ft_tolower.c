/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tolower.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/27 15:22:13 by emoraga           #+#    #+#             */
/*   Updated: 2026/09/27 15:23:06 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

int	ft_tolower(int c)
{
	if (c <= 'Z' && c >= 'A')
		return (c + 32);
	return (c);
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
		if (ft_tolower(c) != tolower(c))
		{
			printf("KO: c = %d\n", c);
			errors++;
		}
		c++;
	}
	printf("ft_tolower: %s\n", errors ? "KO" : "OK");
	return (0);
}
*/
