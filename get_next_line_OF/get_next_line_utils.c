/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 14:14:46 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/17 16:16:54 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

int	str_len(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

int	is_in(char *str, char c)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == c)
			return (i);
		i++;
	}
	return (-1);
}

char	*str_split(char *str)
{
	char	*retval;
	int		i;
	int		index;

	index = is_in(str, '\n');
	index++;
	retval = malloc(sizeof(char) * (index + 1));
	if (!retval)
		return (NULL);
	i = 0;
	while (i < index)
	{
		retval[i] = str[i];
		i++;
	}
	retval[i] = '\0';
	i = 0;
	while (str[i + index])
	{
		str[i] = str[i + index];
		i++;
	}
	str[i] = '\0';
	return (retval);
}

void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;
	size_t				i;

	d = (unsigned char *)dst;
	s = (const unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

char	*str_append(char *fst, char *scd)
{
	char	*retval;
	int		len_fst;
	int		len_scd;
	int		i;

	len_fst = str_len(fst);
	len_scd = str_len(scd);
	retval = malloc(sizeof(char) * (len_fst + len_scd + 1));
	if (!retval)
		return (NULL);
	i = 0;
	while (i < len_fst)
	{
		retval[i] = fst[i];
		i++;
	}
	while ((i - len_fst) < len_scd)
	{
		retval[i] = scd[i - len_fst];
		i++;
	}
	retval[i] = '\0';
	return (retval);
}
