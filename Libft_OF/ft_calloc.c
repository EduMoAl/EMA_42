/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_calloc.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 10:41:08 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/03 11:17:39 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	*ft_calloc(size_t nmemb, size_t size)
{
	size_t	total_size;
	size_t	i;
	char	*v;

	if (nmemb && size > (size_t)-1 / nmemb)
		return (NULL);
	total_size = nmemb * size;
	v = malloc(total_size);
	if (!v)
		return (NULL);
	i = 0;
	while (i + 8 <= total_size)
	{
		*(unsigned long long *)(v + i) = 0;
		i += 8;
	}
	while (i < total_size)
		v[i++] = 0;
	return ((void *) v);
}

/*
int	main(void)
{
	int		*p;
	int		i;
	int		ok;

	p = ft_calloc(10, sizeof(int));
	ok = (p != NULL);
	i = 0;
	while (p && i < 10)
		ok = ok && (p[i++] == 0);
	printf("calloc(10, int) a cero: %s\n", ok ? "OK" : "KO");
	free(p);
	p = ft_calloc((size_t)-1, 2);
	printf("overflow => NULL: %s\n", p == NULL ? "OK" : "KO");
	p = ft_calloc(0, 0);
	printf("calloc(0, 0) liberable: %s\n", p ? "OK (puntero)" : "NULL");
	free(p);
	return (0);
}
*/
