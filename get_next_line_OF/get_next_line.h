/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/17 14:16:26 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/17 14:29:15 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*error(char *prev, char *to_free);
char	*create_line(int fd, char *prev, char *buff_read);
int		read_unit(int fd, char *buff);
char	*prepare_return(char *retval, char *prev);
int		str_len(char *str);
int		is_in(char *str, char c);
char	*str_split(char *str);
char	*str_append(char *fst, char *scd);
void	*ft_memcpy(void *dst, const void *src, size_t n);

#endif
