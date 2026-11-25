/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:50:13 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:50:28 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	ft_bzero(void *p, size_t n)
{
	unsigned char	*s;

	s = (unsigned char *)p;
	while (n > 0)
	{
		s[n - 1] = '\0';
		n--;
	}
}

/*
int	main(void)
{
	char	a[20];
	char	b[20];

	memset(a, 'x', 20);
	memset(b, 'x', 20);
	memset(a, 0, 8);
	ft_bzero(b, 8);
	printf("bzero 8: %s\n", memcmp(a, b, 20) == 0 ? "OK" : "KO");
	ft_bzero(b, 0);
	printf("bzero 0 no cambia: %s\n", memcmp(a, b, 20) == 0 ? "OK" : "KO");
	return (0);
}
*/
