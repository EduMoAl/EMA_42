/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prtf_chars.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:29:03 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/25 10:29:06 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	prtf_putchar(char c)
{
	if (write(1, &c, 1) == 1)
		return (1);
	return (-1);
}

int	prtf_char(va_list *ptr_ap)
{
	char	c;

	c = (char)va_arg(*ptr_ap, int);
	return (prtf_putchar(c));
}

int	prtf_str(va_list *ptr_ap)
{
	char	*str;
	int		len;

	str = va_arg(*ptr_ap, char *);
	if (!str)
	{
		if (write(1, "(null)", 6) == 6)
			return (6);
		return (-1);
	}
	len = prtf_strlen(str);
	if (len == write(1, str, len))
		return (len);
	return (-1);
}

int	prtf_per(void)
{
	return (prtf_putchar('%'));
}

int	prtf_err(char c)
{
	if (write(1, "%", 1) != 1)
		return (-1);
	if (write(1, &c, 1) != 1)
		return (-1);
	return (2);
}
