/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 19:47:14 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 19:51:41 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if (s[i] == (char)c)
		return ((char *)&s[i]);
	return (NULL);
}

/*
int	main(void)
{
	char	*s = "hello world";
	int		cs[] = {'h', 'o', 'l', 'w', 'z', '\0', 'h' + 256};
	int		i;

	i = 0;
	while (i < 7)
	{
		printf("c=%d: %s\n", cs[i], ft_strchr(s, cs[i]) == strchr(s, cs[i])
			? "OK" : "KO");
		i++;
	}
	return (0);
}
*/
