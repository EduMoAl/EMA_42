/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 19:34:43 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 19:36:35 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

size_t	ft_strlcat(char *dest, const char *src, size_t dsize)
{
	size_t	dest_len;
	size_t	src_len;

	src_len = ft_strlen(src);
	dest_len = 0;
	while (dest_len < dsize && dest[dest_len])
		dest_len++;
	if (dest_len == dsize)
		return (dsize + src_len);
	if (src_len < dsize - dest_len)
		ft_memcpy(dest + dest_len, src, src_len + 1);
	else
	{
		ft_memcpy(dest + dest_len, src, dsize - dest_len - 1);
		dest[dsize - 1] = '\0';
	}
	return (dest_len + src_len);
}

/*
int	main(void)
{
	char	dst[20];
	size_t	r;

	strcpy(dst, "abc");
	r = ft_strlcat(dst, "def", 20);
	printf("size 20: ret=%zu (esp. 6) dst=\"%s\" (esp. abcdef)\n", r, dst);
	strcpy(dst, "abc");
	r = ft_strlcat(dst, "def", 5);
	printf("size 5:  ret=%zu (esp. 6) dst=\"%s\" (esp. abcd)\n", r, dst);
	strcpy(dst, "abc");
	r = ft_strlcat(dst, "def", 2);
	printf("size 2:  ret=%zu (esp. 5) dst=\"%s\" (esp. abc)\n", r, dst);
	return (0);
}
*/
