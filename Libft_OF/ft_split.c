/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/03 13:30:23 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/03 15:18:34 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

static int	len_to_c(char const *s, char c)
{
	int	i;

	i = 0;
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

static int	count_words(char const *s, char c)
{
	int	new_wrd;
	int	i;
	int	retval;

	retval = 0;
	new_wrd = 1;
	i = 0;
	while (s[i])
	{
		if (s[i] == c)
			new_wrd = 1;
		if (s[i] != c)
		{
			if (new_wrd == 1)
				retval += 1;
			new_wrd = 0;
		}
		i++;
	}
	return (retval);
}

static char	*make_word(char const *s, char c)
{
	int		len_wrd;
	char	*str;

	len_wrd = len_to_c(s, c);
	str = malloc(sizeof(char) * (len_wrd + 1));
	if (!str)
		return (NULL);
	str[len_wrd] = '\0';
	while (len_wrd > 0)
	{
		str[len_wrd - 1] = s[len_wrd - 1];
		len_wrd--;
	}
	return (str);
}

static char	**free_all(char **v, int count)
{
	while (count > 0)
		free(v[--count]);
	free(v);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	int		n_wrd;
	int		count;
	int		i;
	char	**v;

	if (!s)
		return (NULL);
	n_wrd = count_words(s, c);
	v = ft_calloc(n_wrd + 1, sizeof(char *));
	if (!(v))
		return (NULL);
	i = 0;
	count = 0;
	while (count < n_wrd)
	{
		while (s[i] && s[i] == c)
			i++;
		v[count] = make_word(&(s[i]), c);
		if (!v[count])
			return (free_all(v, count));
		count++;
		while (s[i] && s[i] != c)
			i++;
	}
	return (v);
}

/*
static void	show(char *s, char c)
{
	char	**v;
	int		i;

	v = ft_split(s, c);
	printf("split(\"%s\", '%c'):", s, c);
	i = 0;
	while (v && v[i])
	{
		printf(" [%s]", v[i]);
		free(v[i]);
		i++;
	}
	printf(" (%d palabras)\n", i);
	free(v);
}

int	main(void)
{
	show("hola que tal", ' ');
	show("  hola   que  tal  ", ' ');
	show("sinseparador", ' ');
	show("", ' ');
	show("     ", ' ');
	show("a,b,,c", ',');
	return (0);
}
*/
