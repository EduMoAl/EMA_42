/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:33:07 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 22:40:13 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	int		retval;
	size_t	count;

	if (n == 0)
		return (0);
	retval = 0;
	count = 1;
	while (*s1 && *s2 && count < n)
	{
		retval = (unsigned char)*s1 - (unsigned char)*s2;
		if (retval != 0)
			return (retval);
		s1 += 1;
		s2 += 1;
		count ++;
	}
	retval = (unsigned char)*s1 - (unsigned char)*s2;
	return (retval);
}

/*
int	main(void)
{
	char	*a[] = {"abc", "abc", "abd", "abc", "", "a", "\200", "abcdef"};
	char	*b[] = {"abc", "abd", "abc", "abcd", "a", "", "a", "abcxyz"};
	size_t	n[] = {3, 3, 3, 5, 1, 1, 1, 3};
	int		i;
	int		x;
	int		y;

	i = 0;
	while (i < 8)
	{
		x = ft_strncmp(a[i], b[i], n[i]);
		y = strncmp(a[i], b[i], n[i]);
		printf("(%d) ft=%d libc=%d %s\n", i, x, y,
			(x > 0) == (y > 0) && (x < 0) == (y < 0) ? "OK" : "KO");
		i++;
	}
	return (0);
}
*/
