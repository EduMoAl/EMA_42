/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 11:29:02 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/03 12:34:31 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char	*str;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = ft_strlen(s);
	if (start >= s_len)
		len = 0;
	else if (len > s_len - start)
		len = s_len - start;
	str = malloc(sizeof(char) * (len + 1));
	if (!(str))
		return (0);
	str[len] = '\0';
	while (len > 0)
	{
		str[len - 1] = s[start + len - 1];
		len--;
	}
	return (str);
}

/*
int	main(void)
{
	char	*r;

	r = ft_substr("hola mundo", 5, 5);
	printf("(5,5):   \"%s\" (esp. mundo)\n", r);
	free(r);
	r = ft_substr("hola mundo", 5, 100);
	printf("(5,100): \"%s\" (esp. mundo)\n", r);
	free(r);
	r = ft_substr("hola", 4, 3);
	printf("(4,3):   \"%s\" (esp. vacio)\n", r);
	free(r);
	r = ft_substr("hola", 10, 3);
	printf("(10,3):  \"%s\" (esp. vacio)\n", r);
	free(r);
	r = ft_substr("hola", 0, 0);
	printf("(0,0):   \"%s\" (esp. vacio)\n", r);
	free(r);
	return (0);
}
*/
