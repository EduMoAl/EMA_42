/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcpy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 18:45:14 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 19:33:28 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

size_t	ft_strlcpy(char *dst, const char *src, size_t siz)
{
	size_t	i;

	if (!(siz == 0))
	{
		i = 0;
		while (i < siz - 1 && src[i])
		{
			dst[i] = src[i];
			i++;
		}
		dst[i] = '\0';
	}
	return (ft_strlen(src));
}

/*
int	main(void)
{
	char	dst[20];
	size_t	r;

	memset(dst, 'x', 20);
	r = ft_strlcpy(dst, "hello", 20);
	printf("size 20: ret=%zu (esp. 5) dst=\"%s\" (esp. hello)\n", r, dst);
	memset(dst, 'x', 20);
	r = ft_strlcpy(dst, "hello", 3);
	printf("size 3:  ret=%zu (esp. 5) dst=\"%s\" (esp. he)\n", r, dst);
	memset(dst, 'x', 20);
	r = ft_strlcpy(dst, "hello", 0);
	printf("size 0:  ret=%zu (esp. 5) dst[0]=%c (esp. x)\n", r, dst[0]);
	return (0);
}
*/
