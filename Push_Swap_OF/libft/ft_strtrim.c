/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 12:35:22 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/03 13:25:25 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

static int	in_string(char c, const char *str)
{
	int	len;
	int	i;

	i = 0;
	len = ft_strlen(str);
	while (i < len)
	{
		if (c == str[i])
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *s1, const char *set)
{
	int		i;
	int		len;
	int		start;
	char	*v;

	if (!s1 || !set)
		return (NULL);
	len = ft_strlen(s1);
	i = 0;
	while (in_string(s1[i], set))
		i++;
	start = i;
	i = len;
	while (i > start && in_string(s1[i - 1], set))
		i--;
	v = ft_substr(s1, start, i - start);
	return (v);
}

/*
int	main(void)
{
	char	*r;

	r = ft_strtrim("  hola mundo  ", " ");
	printf("\"%s\" (esp. hola mundo)\n", r);
	free(r);
	r = ft_strtrim("xxhixx", "x");
	printf("\"%s\" (esp. hi)\n", r);
	free(r);
	r = ft_strtrim("     ", " ");
	printf("\"%s\" (esp. vacio)\n", r);
	free(r);
	r = ft_strtrim("", "abc");
	printf("\"%s\" (esp. vacio)\n", r);
	free(r);
	r = ft_strtrim("abc", "");
	printf("\"%s\" (esp. abc)\n", r);
	free(r);
	return (0);
}
*/
