/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 09:20:47 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/10 09:24:58 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
/* # include <stdio.h> */
/* # include <string.h> */
/* # include <limits.h> */

static long	negative_zero(int n, int fd)
{
	if (n < 0)
	{
		ft_putchar_fd('-', fd);
		return (-(long)n);
	}
	if (n == 0)
		ft_putchar_fd('0', fd);
	return (n);
}

void	ft_putnbr_fd(int n, int fd)
{
	long	nb;
	long	i;
	long	pow;
	char	c;

	nb = negative_zero(n, fd);
	pow = 1;
	i = nb / pow;
	while (i > 0)
	{
		pow *= 10;
		i = nb / pow;
	}
	pow = pow / 10;
	while (pow > 0)
	{
		c = '0' + (nb / pow);
		ft_putchar_fd(c, fd);
		nb = nb % pow;
		pow = pow / 10;
	}
}

/*
int	main(void)
{
	int	t[] = {0, 1, -1, 10, -10, 42, 1000000000, INT_MAX, INT_MIN};
	int	i;

	i = 0;
	while (i < 9)
	{
		ft_putnbr_fd(t[i], 1);
		ft_putchar_fd('\n', 1);
		i++;
	}
	return (0);
}
*/
