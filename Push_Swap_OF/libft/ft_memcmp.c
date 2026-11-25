/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:45:33 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 22:46:01 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

int	ft_memcmp(const void *p1, const void *p2, size_t n)
{
	size_t			i;
	unsigned char	*p1_uc;
	unsigned char	*p2_uc;

	p1_uc = (unsigned char *)p1;
	p2_uc = (unsigned char *)p2;
	i = 0;
	while (i < n)
	{
		if (p1_uc[i] != p2_uc[i])
			return (p1_uc[i] - p2_uc[i]);
		i++;
	}
	return (0);
}

/*
int	main(void)
{
	char	*a[] = {"abc", "abc", "abd", "ab\0c", "\200", "abc"};
	char	*b[] = {"abc", "abd", "abc", "ab\0d", "a", "xyz"};
	size_t	n[] = {3, 3, 3, 4, 1, 0};
	int		i;
	int		x;
	int		y;

	i = 0;
	while (i < 6)
	{
		x = ft_memcmp(a[i], b[i], n[i]);
		y = memcmp(a[i], b[i], n[i]);
		printf("(%d) ft=%d libc=%d %s\n", i, x, y,
			(x > 0) == (y > 0) && (x < 0) == (y < 0) ? "OK" : "KO");
		i++;
	}
	return (0);
}
*/
