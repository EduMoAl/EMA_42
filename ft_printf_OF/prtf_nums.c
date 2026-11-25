/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prtf_nums.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:30:52 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/25 10:30:57 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	prtf_ptr(va_list *ptr_ap)
{
	unsigned long	addr;
	int				wrt_char;
	int				prefix;

	addr = (unsigned long)va_arg(*ptr_ap, void *);
	prefix = 0;
	if (addr)
	{
		if (prtf_putchar('0') != 1 || prtf_putchar('x') != 1)
			return (-1);
		prefix = 2;
	}
	else
	{
		if (write(1, "(nil)", 5) != 5)
			return (-1);
		return (5);
	}
	wrt_char = prtf_putnbr_base(addr, "0123456789abcdef");
	if (wrt_char == -1)
		return (-1);
	return (wrt_char + prefix);
}

int	prtf_dec(va_list *ptr_ap)
{
	long	n;
	int		wrt_char;
	int		is_negative;

	n = va_arg(*ptr_ap, int);
	is_negative = 0;
	if (n < 0)
	{
		n *= -1;
		if (prtf_putchar('-') != 1)
			return (-1);
		is_negative = 1;
	}
	wrt_char = prtf_putnbr_base(n, "0123456789");
	if (wrt_char == -1)
		return (-1);
	return (wrt_char + is_negative);
}

int	prtf_u_int(va_list *ptr_ap)
{
	unsigned int	u;

	u = va_arg(*ptr_ap, unsigned int);
	return (prtf_putnbr_base(u, "0123456789"));
}

int	prtf_hex_low(va_list *ptr_ap)
{
	unsigned int	u;

	u = va_arg(*ptr_ap, unsigned int);
	return (prtf_putnbr_base(u, "0123456789abcdef"));
}

int	prtf_hex_upp(va_list *ptr_ap)
{
	unsigned int	u;

	u = va_arg(*ptr_ap, unsigned int);
	return (prtf_putnbr_base(u, "0123456789ABCDEF"));
}
