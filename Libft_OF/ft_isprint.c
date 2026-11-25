/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isprint.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:47:58 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:48:04 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

int	ft_isprint(int c)
{
	if (c > 31 && c < 127)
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
		if (!!ft_isprint(c) != !!isprint(c))
		{
			printf("KO: c = %d\n", c);
			errors++;
		}
		c++;
	}
	printf("ft_isprint: %s\n", errors ? "KO" : "OK");
	return (0);
}
*/
