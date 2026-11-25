/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 22:20:27 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 22:29:25 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

char	*ft_strrchr(const char *s, int c)
{
	int		i;
	char	*ret_val;

	ret_val = NULL;
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			ret_val = (char *)&s[i];
		i++;
	}
	if (s[i] == (char)c)
		ret_val = (char *)&s[i];
	return (ret_val);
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
		printf("c=%d: %s\n", cs[i], ft_strrchr(s, cs[i]) == strrchr(s, cs[i])
			? "OK" : "KO");
		i++;
	}
	return (0);
}
*/
