/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 16:48:44 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 16:48:49 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

/*
int	main(void)
{
	char	*t[] = {"", "a", "hola", "hola mundo", "42 Barcelona\n"};
	int		i;

	i = 0;
	while (i < 5)
	{
		printf("\"%s\": ft=%zu libc=%zu %s\n", t[i], ft_strlen(t[i]),
			strlen(t[i]), ft_strlen(t[i]) == strlen(t[i]) ? "OK" : "KO");
		i++;
	}
	return (0);
}
*/
