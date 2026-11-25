/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prtf_utilities.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:29:35 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/25 10:29:38 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

size_t	prtf_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

int	prtf_putnbr_base(unsigned long n, char *base)
{
	unsigned long	len;
	int				count;

	len = prtf_strlen(base);
	count = 0;
	if (n >= len)
	{
		count = prtf_putnbr_base(n / len, base);
		if (count == -1)
			return (-1);
	}
	if (prtf_putchar(base[n % len]) != 1)
		return (-1);
	return (count + 1);
}
