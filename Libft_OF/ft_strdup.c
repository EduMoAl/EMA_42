/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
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

char	*ft_strdup(const char *s)
{
	size_t	n;
	size_t	i;
	char	*new_s;

	n = ft_strlen(s);
	new_s = (char *)malloc((n + 1) * sizeof(char));
	if (!new_s)
		return (NULL);
	i = 0;
	while (i < n)
	{
		new_s[i] = s[i];
		i++;
	}
	new_s[i] = '\0';
	return (new_s);
}

/*
int	main(void)
{
	char	*s = "hola mundo";
	char	*d;

	d = ft_strdup(s);
	printf("copia: \"%s\" %s\n", d, strcmp(s, d) == 0 ? "OK" : "KO");
	printf("distinto puntero: %s\n", d != s ? "OK" : "KO");
	free(d);
	d = ft_strdup("");
	printf("vacia: \"%s\" %s\n", d, d && d[0] == '\0' ? "OK" : "KO");
	free(d);
	return (0);
}
*/
