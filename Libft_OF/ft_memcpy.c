/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:51:11 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:51:31 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char	*dest_uc;
	unsigned char	*src_uc;

	if (!dest && !src)
		return (NULL);
	dest_uc = (unsigned char *)dest;
	src_uc = (unsigned char *)src;
	while (n > 0)
	{
		dest_uc[n - 1] = (unsigned char)src_uc[n - 1];
		n--;
	}
	return (dest_uc);
}

/*
int	main(void)
{
	char	a[20];
	char	b[20];

	memset(a, 'x', 20);
	memset(b, 'x', 20);
	memcpy(a, "hello world", 12);
	ft_memcpy(b, "hello world", 12);
	printf("memcpy 12: %s\n", memcmp(a, b, 20) == 0 ? "OK" : "KO");
	printf("n=0: %s\n", ft_memcpy(b, "zzz", 0) == b ? "OK" : "KO");
	printf("resultado: %s\n", b);
	return (0);
}
*/
