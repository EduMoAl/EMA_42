/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   choose_mode.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/25 10:04:11 by emoraga           #+#    #+#             */
/*   Updated: 2026/10/25 10:04:18 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

int	choose_mode(va_list *ptr_ap, char c)
{
	if (c == 'c')
		return (prtf_char(ptr_ap));
	else if (c == 's')
		return (prtf_str(ptr_ap));
	else if (c == 'p')
		return (prtf_ptr(ptr_ap));
	else if (c == 'd' || c == 'i')
		return (prtf_dec(ptr_ap));
	else if (c == 'u')
		return (prtf_u_int(ptr_ap));
	else if (c == 'x')
		return (prtf_hex_low(ptr_ap));
	else if (c == 'X')
		return (prtf_hex_upp(ptr_ap));
	else if (c == '%')
		return (prtf_per());
	return (prtf_err(c));
}
