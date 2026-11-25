/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:49:27 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:49:51 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	*ft_memset(void *p, int x, size_t n)
{
	unsigned char	*s;

	s = (unsigned char *)p;
	while (n > 0)
	{
		s[n - 1] = (unsigned char)x;
		n--;
	}
	return (s);
}

/*
int	main(void)
{
	char	a[20];
	char	b[20];

	memset(a, 'x', 20);
	memset(b, 'x', 20);
	memset(a, 'A', 7);
	ft_memset(b, 'A', 7);
	printf("memset 7: %s\n", memcmp(a, b, 20) == 0 ? "OK" : "KO");
	memset(a, 300, 5);
	ft_memset(b, 300, 5);
	printf("memset c=300: %s\n", memcmp(a, b, 20) == 0 ? "OK" : "KO");
	printf("devuelve s: %s\n", ft_memset(b, 0, 0) == b ? "OK" : "KO");
	return (0);
}
*/
