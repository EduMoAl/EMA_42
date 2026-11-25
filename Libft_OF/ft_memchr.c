/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:41:27 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 22:44:25 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	*ft_memchr(const void *s, int c, size_t n)
{
	unsigned char	*s_uc;
	unsigned char	c_uc;
	size_t			i;

	s_uc = (unsigned char *)s;
	c_uc = (unsigned char)c;
	i = 0;
	while (i < n)
	{
		if (s_uc[i] == c_uc)
			return (&s_uc[i]);
		i++;
	}
	return (NULL);
}

/*
int	main(void)
{
	char	s[] = "hello\0world";

	printf("'o' n=11: %s\n", ft_memchr(s, 'o', 11) == memchr(s, 'o', 11)
		? "OK" : "KO");
	printf("'w' tras el \\0: %s\n", ft_memchr(s, 'w', 11) == memchr(s, 'w', 11)
		? "OK" : "KO");
	printf("'o' n=4 (no llega): %s\n", ft_memchr(s, 'o', 4) == memchr(s, 'o', 4)
		? "OK" : "KO");
	printf("n=0: %s\n", ft_memchr(s, 'h', 0) == NULL ? "OK" : "KO");
	printf("c=h+256: %s\n", ft_memchr(s, 'h' + 256, 5) == s ? "OK" : "KO");
	return (0);
}
*/
