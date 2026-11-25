/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 09:46:59 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/17 16:35:10 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line.h"

char	*error(char *prev, char *to_free)
{
	free(to_free);
	prev[0] = '\0';
	return (NULL);
}

char	*create_line(int fd, char *prev, char *buff_read)
{
	char	*retval;
	char	*aux;
	int		n_bites;

	retval = str_append("", "");
	n_bites = 1;
	buff_read[0] = '\0';
	while (retval && is_in(buff_read, '\n') == -1 && n_bites > 0)
	{
		n_bites = read_unit(fd, buff_read);
		if (n_bites < 0)
			return (error(prev, retval));
		aux = retval;
		retval = str_append(aux, buff_read);
		free(aux);
	}
	if (!retval || (!retval[0] && !prev[0]))
		return (error(prev, retval));
	return (retval);
}

int	read_unit(int fd, char *buff)
{
	int	n_read;

	n_read = read(fd, buff, BUFFER_SIZE);
	if (n_read < 0)
		return (-1);
	buff[n_read] = '\0';
	return (n_read);
}

char	*prepare_return(char *retval, char *prev)
{
	char	*aux;
	char	*aux_2;

	aux = retval;
	if (is_in(aux, '\n') != -1)
	{
		retval = str_split(aux);
		if (!retval)
			return (error(prev, aux));
		aux_2 = retval;
		retval = str_append(prev, aux_2);
		free(aux_2);
		if (!retval)
			return (error(prev, aux));
		ft_memcpy(prev, aux, str_len(aux) + 1);
	}
	else
	{
		retval = str_append(prev, retval);
		prev[0] = '\0';
	}
	free(aux);
	return (retval);
}

char	*get_next_line(int fd)
{
	static char	prev[BUFFER_SIZE + 1UL];
	char		*retval;
	char		*buff_read;
	int			count;

	count = is_in(prev, '\n');
	if (count != -1)
	{
		retval = str_split(prev);
		return (retval);
	}
	buff_read = malloc(sizeof(char) * (((size_t)BUFFER_SIZE) + 1));
	if (!buff_read)
		return (error(prev, NULL));
	retval = create_line(fd, prev, buff_read);
	if (!retval)
		return (error(prev, buff_read));
	retval = prepare_return(retval, prev);
	free(buff_read);
	return (retval);
}
