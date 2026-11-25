/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putchar_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 08:46:50 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 08:46:58 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

/*
int	main(void)
{
	ft_putchar_fd('4', 1);
	ft_putchar_fd('2', 1);
	ft_putchar_fd('\n', 1);
	ft_putchar_fd('E', 2);
	ft_putchar_fd('\n', 2);
	return (0);
}
*/
