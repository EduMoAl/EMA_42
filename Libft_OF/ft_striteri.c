/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_striteri.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 08:43:19 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 08:45:48 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <ctype.h> */

void	ft_striteri(char *s, void (*f)(unsigned int, char *))
{
	int	len;

	if (!s || !f)
		return ;
	len = ft_strlen(s);
	while (len > 0)
	{
		f(len - 1, &(s[len - 1]));
		len--;
	}
}

/*
static void	f(unsigned int i, char *c)
{
	if (i % 2 == 0)
		*c = toupper(*c);
}

int	main(void)
{
	char	s[] = "hola mundo";

	ft_striteri(s, f);
	printf("\"%s\" (esp. HoLa mUnDo)\n", s);
	return (0);
}
*/
