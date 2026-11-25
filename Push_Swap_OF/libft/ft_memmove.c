/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 17:22:30 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 18:33:23 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	*ft_memcpy(void *dest, const void *src, size_t n);

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	size_t	i;
	char	*dest_false;
	char	*src_false;

	dest_false = (char *)dest;
	src_false = (char *)src;
	if (dest_false < src_false)
	{
		i = 0;
		while (i < n)
		{
			dest_false[i] = src_false[i];
			i++;
		}
	}
	else
		return (ft_memcpy(dest, src, n));
	return (dest);
}

/*
int	main(void)
{
	char	a[] = "abcdefghij";
	char	b[] = "abcdefghij";

	memmove(a + 2, a, 6);
	ft_memmove(b + 2, b, 6);
	printf("solapa hacia delante: %s (%s)\n", b, strcmp(a, b) ? "KO" : "OK");
	memmove(a, a + 2, 6);
	ft_memmove(b, b + 2, 6);
	printf("solapa hacia atras:   %s (%s)\n", b, strcmp(a, b) ? "KO" : "OK");
	return (0);
}
*/
