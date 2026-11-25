/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:04:37 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/25 10:20:09 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

static int	error(va_list *ptr_ap)
{
	va_end(*ptr_ap);
	return (-1);
}

static int	handle_char(va_list *ap, const char *s, int *i)
{
	if (s[*i] != '%')
		return (prtf_putchar(s[*i]));
	(*i)++;
	if (!s[*i])
		return (-1);
	return (choose_mode(ap, s[*i]));
}

int	ft_printf(const char *s, ...)
{
	va_list	ap;
	int		i;
	int		total_len;
	int		printed;

	va_start(ap, s);
	i = 0;
	total_len = 0;
	while (s[i])
	{
		printed = handle_char(&ap, s, &i);
		if (printed == -1)
			return (error(&ap));
		total_len += printed;
		i++;
	}
	va_end(ap);
	return (total_len);
}
