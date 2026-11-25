/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:47:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 22:50:57 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

char	*ft_strnstr(const char *big, const char *little, size_t len)
{
	size_t	i;
	size_t	j;

	if (!*little)
		return ((char *)big);
	i = 0;
	while (i < len && big[i])
	{
		j = 0;
		while (little[j] && i + j < len && big[i + j] == little[j])
			j++;
		if (!little[j])
			return ((char *)&big[i]);
		i++;
	}
	return (NULL);
}

/*
int	main(void)
{
	char	*s = "hola mundo";

	printf("mundo, 10: %s (esp. mundo)\n", ft_strnstr(s, "mundo", 10));
	printf("mundo, 9:  %s (esp. (null))\n", ft_strnstr(s, "mundo", 9));
	printf("hola, 4:   %s (esp. hola mundo)\n", ft_strnstr(s, "hola", 4));
	printf("'', 0:     %s (esp. hola mundo)\n", ft_strnstr(s, "", 0));
	printf("xyz, 10:   %s (esp. (null))\n", ft_strnstr(s, "xyz", 10));
	printf("o, 3:      %s (esp. ola mundo)\n", ft_strnstr(s, "o", 3));
	return (0);
}
*/
