/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 08:39:34 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 08:41:55 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	int		len;
	char	*f_s;

	if (!s || !f)
		return (NULL);
	len = ft_strlen(s);
	f_s = malloc(sizeof(char) * (len + 1));
	if (!f_s)
		return (NULL);
	f_s[len] = '\0';
	while (len > 0)
	{
		f_s[len - 1] = f(len - 1, s[len - 1]);
		len --;
	}
	return (f_s);
}

/*
static char	f(unsigned int i, char c)
{
	if (i % 2 == 0)
		return (toupper(c));
	return (c);
}

int	main(void)
{
	char	*r;

	r = ft_strmapi("hola mundo", f);
	printf("\"%s\" (esp. HoLa mUnDo)\n", r);
	free(r);
	r = ft_strmapi("", f);
	printf("\"%s\" (esp. vacio)\n", r);
	free(r);
	return (0);
}
*/
